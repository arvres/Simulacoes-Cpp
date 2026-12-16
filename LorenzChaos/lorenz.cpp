#include <opencv2/opencv.hpp>
#include <deque>
#include <cmath>
#include <string>
#include <iomanip>
#include <sstream>
#include <algorithm>

struct Vec3 {
    double x, y, z;

    Vec3 operator+(const Vec3& other) const {
        return {x + other.x, y + other.y, z + other.z};
    }

    Vec3 operator-(const Vec3& other) const {
        return {x - other.x, y - other.y, z - other.z};
    }

    Vec3 operator*(double scalar) const {
        return {x * scalar, y * scalar, z * scalar};
    }

    double norm() const {
        return std::sqrt(x * x + y * y + z * z);
    }
};

class LorenzSimulator {
private:
    double sigma, rho, beta;

    Vec3 derivatives(const Vec3& s) const {
        return {
            sigma * (s.y - s.x),
            s.x * (rho - s.z) - s.y,
            s.x * s.y - beta * s.z
        };
    }

public:
    LorenzSimulator(double s = 10.0, double r = 28.0, double b = 8.0 / 3.0)
        : sigma(s), rho(r), beta(b) {}

    Vec3 stepRK4(const Vec3& current, double dt) const {
        Vec3 k1 = derivatives(current);
        Vec3 k2 = derivatives(current + k1 * (dt * 0.5));
        Vec3 k3 = derivatives(current + k2 * (dt * 0.5));
        Vec3 k4 = derivatives(current + k3 * dt);
        return current + (k1 + k2 * 2.0 + k3 * 2.0 + k4) * (dt / 6.0);
    }
};

cv::Point project3Dto2D(const Vec3& p, double angleY, double angleX, double scale, int width, int height) {
    double x = p.x;
    double y = p.y;
    double z = p.z - 27.0;

    double x_rot = x * std::cos(angleY) - z * std::sin(angleY);
    double z_rot = x * std::sin(angleY) + z * std::cos(angleY);
    double y_rot = y * std::cos(angleX) - z_rot * std::sin(angleX);

    int screen_x = static_cast<int>(width / 2.0 + x_rot * scale);
    int screen_y = static_cast<int>(height / 2.0 - y_rot * scale);

    return cv::Point(screen_x, screen_y);
}

// Desenha um rastro com gradiente de cor customizável (BGR)
void drawTrail(cv::Mat& canvas, const std::deque<Vec3>& trail, double angleY, double angleX,
               double scale, int width, int height, cv::Scalar baseColor) {
    for (size_t i = 1; i < trail.size(); ++i) {
        cv::Point p1 = project3Dto2D(trail[i - 1], angleY, angleX, scale, width, height);
        cv::Point p2 = project3Dto2D(trail[i], angleY, angleX, scale, width, height);

        double ratio = static_cast<double>(i) / trail.size();
        double fade = std::pow(ratio, 1.4);

        cv::Scalar color(
            baseColor[0] * fade,
            baseColor[1] * fade,
            baseColor[2] * fade
        );

        cv::line(canvas, p1, p2, color, 1, cv::LINE_AA);
    }

    if (!trail.empty()) {
        cv::Point head = project3Dto2D(trail.back(), angleY, angleX, scale, width, height);
        cv::circle(canvas, head, 4, baseColor, -1, cv::LINE_AA);
    }
}

// Desenha o gráfico HUD da distância euclidiana no canto inferior direito
void drawDistancePlot(cv::Mat& canvas, const std::deque<double>& distHistory, double currentDist, double simTime) {
    const int boxW = 320;
    const int boxH = 140;
    const int margin = 20;
    const int x0 = canvas.cols - boxW - margin;
    const int y0 = canvas.rows - boxH - margin;

    // Fundo semi-transparente do gráfico
    cv::Mat roi = canvas(cv::Rect(x0, y0, boxW, boxH));
    cv::Mat overlay(boxH, boxW, CV_8UC3, cv::Scalar(28, 28, 35));
    cv::addWeighted(overlay, 0.85, roi, 0.15, 0, roi);
    cv::rectangle(canvas, cv::Rect(x0, y0, boxW, boxH), cv::Scalar(80, 80, 95), 1);

    // Texto de telemetria
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(2) << "t: " << simTime << "s | Dist: " << currentDist;
    cv::putText(canvas, ss.str(), cv::Point(x0 + 10, y0 + 20),
                cv::FONT_HERSHEY_SIMPLEX, 0.48, cv::Scalar(220, 220, 220), 1, cv::LINE_AA);

    if (distHistory.size() < 2) return;

    // Escala Y fixa em 65.0 (diâmetro máximo aproximado do atrator de Lorenz)
    const double maxDist = 65.0;
    const int plotTop = y0 + 32;
    const int plotBottom = y0 + boxH - 10;
    const int plotHeight = plotBottom - plotTop;

    for (size_t i = 1; i < distHistory.size(); ++i) {
        int px1 = x0 + 10 + static_cast<int>((static_cast<double>(i - 1) / distHistory.size()) * (boxW - 20));
        int px2 = x0 + 10 + static_cast<int>((static_cast<double>(i) / distHistory.size()) * (boxW - 20));

        double norm1 = std::min(1.0, distHistory[i - 1] / maxDist);
        double norm2 = std::min(1.0, distHistory[i] / maxDist);

        int py1 = plotBottom - static_cast<int>(norm1 * plotHeight);
        int py2 = plotBottom - static_cast<int>(norm2 * plotHeight);

        cv::line(canvas, cv::Point(px1, py1), cv::Point(px2, py2), cv::Scalar(120, 255, 140), 1, cv::LINE_AA);
    }
}

int main() {
    const int WIDTH = 1100;
    const int HEIGHT = 800;
    const double dt = 0.005;
    const size_t MAX_TRAIL = 2200;
    const size_t MAX_PLOT_POINTS = 400;
    const int STEPS_PER_FRAME = 6;
    const double INITIAL_DELTA = 1e-5; // Diferença inicial de 0.00001

    LorenzSimulator sim;

    auto resetSimulation = [&](Vec3& s1, Vec3& s2, std::deque<Vec3>& t1, std::deque<Vec3>& t2,
                               std::deque<double>& distHist, double& simTime) {
        s1 = {0.1, 0.0, 0.0};
        s2 = {0.1 + INITIAL_DELTA, 0.0, 0.0};
        t1.clear();
        t2.clear();
        distHist.clear();
        simTime = 0.0;
    };

    Vec3 state1, state2;
    std::deque<Vec3> trail1, trail2;
    std::deque<double> distHistory;
    double simTime = 0.0;

    resetSimulation(state1, state2, trail1, trail2, distHistory, simTime);

    double angleY = 0.5;
    double angleX = 0.2;
    double scale = 11.5;
    bool auto_rotate = true;

    cv::Mat canvas(HEIGHT, WIDTH, CV_8UC3);

    while (true) {
        canvas = cv::Scalar(16, 16, 20);

        for (int i = 0; i < STEPS_PER_FRAME; ++i) {
            state1 = sim.stepRK4(state1, dt);
            state2 = sim.stepRK4(state2, dt);
            simTime += dt;

            trail1.push_back(state1);
            trail2.push_back(state2);

            if (trail1.size() > MAX_TRAIL) trail1.pop_front();
            if (trail2.size() > MAX_TRAIL) trail2.pop_front();
        }

        double currentDist = (state1 - state2).norm();
        distHistory.push_back(currentDist);
        if (distHistory.size() > MAX_PLOT_POINTS) {
            distHistory.pop_front();
        }

        if (auto_rotate) {
            angleY += 0.006;
        }

        // Desenha partícula 1 (Ciano) e partícula 2 (Laranja)
        drawTrail(canvas, trail1, angleY, angleX, scale, WIDTH, HEIGHT, cv::Scalar(255, 210, 40));
        drawTrail(canvas, trail2, angleY, angleX, scale, WIDTH, HEIGHT, cv::Scalar(40, 140, 255));

        // Linha branca conectando as duas partículas quando começam a se separar
        cv::Point head1 = project3Dto2D(state1, angleY, angleX, scale, WIDTH, HEIGHT);
        cv::Point head2 = project3Dto2D(state2, angleY, angleX, scale, WIDTH, HEIGHT);
        cv::line(canvas, head1, head2, cv::Scalar(255, 255, 255), 1, cv::LINE_AA);

        // Gráfico de distância no canto inferior direito
        drawDistancePlot(canvas, distHistory, currentDist, simTime);

        // Legenda e controles
        cv::putText(canvas, "Particula A (x0 = 0.1)  |  Particula B (x0 = 0.10001)",
                    cv::Point(20, 30), cv::FONT_HERSHEY_SIMPLEX, 0.55, cv::Scalar(220, 220, 220), 1, cv::LINE_AA);
        cv::putText(canvas, "[WASD] Girar | [+/-] Zoom | [R] Resetar | [Espaco] Auto-rotacao | [ESC] Sair",
                    cv::Point(20, 55), cv::FONT_HERSHEY_SIMPLEX, 0.45, cv::Scalar(150, 150, 150), 1, cv::LINE_AA);

        cv::imshow("Efeito Borboleta - Divergencia Caotica (C++ / OpenCV)", canvas);

        int key = cv::waitKey(16);
        if (key == 27) break;
        if (key == 32) auto_rotate = !auto_rotate;
        if (key == 'r' || key == 'R') resetSimulation(state1, state2, trail1, trail2, distHistory, simTime);
        if (key == 'a' || key == 'A') { angleY -= 0.08; auto_rotate = false; }
        if (key == 'd' || key == 'D') { angleY += 0.08; auto_rotate = false; }
        if (key == 'w' || key == 'W') { angleX -= 0.08; }
        if (key == 's' || key == 'S') { angleX += 0.08; }
        if (key == '+' || key == '=') { scale += 0.8; }
        if (key == '-' || key == '_') { scale = std::max(2.0, scale - 0.8); }
    }

    return 0;
}