// Black Hole Simulation with Stars and Gravitational Lensing (Fases 1, 2 e 3)
// Uses OpenGL and GLFW for 3D visual rendering
// Implements Predictor-Corrector Velocity Verlet integration, Einstein ring
// gravitational lensing, Kerr frame-dragging (Lense-Thirring), and interactive controls.

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <deque>
#include <cmath>
#include <cctype>
#include <random>
#include <algorithm>
#include <string>
#include <sstream>
#include <iomanip>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#ifndef M_PI_2
#define M_PI_2 1.57079632679489661923
#endif

// ============================================================
// CONFIGURATION & PHYSICS CONSTANTS (Fase 1 & Fase 3)
// ============================================================
int SCR_WIDTH = 1280;
int SCR_HEIGHT = 800;

// Constante gravitacional calibrada para unidades normalizadas da simulação
// (evita que 6.67430e-11 anule a gravidade em escalas unitárias)
const float G = 1.0f;
const float C_LIGHT = 12.0f;            // Velocidade da luz efetiva para efeitos relativísticos
const float DEFAULT_BH_MASS = 120.0f;
const float DEFAULT_BH_SPIN = 0.85f;    // Parâmetro adimensional de Kerr a* in [0.0, 0.998]
const int   DEFAULT_STAR_COUNT = 320;
const size_t MAX_TRAIL_LENGTH = 28;     // Número de pontos no rastro orbital (Fase 2)

// ============================================================
// DATA STRUCTURES
// ============================================================
struct Vec3 {
    float x, y, z;

    Vec3 operator+(const Vec3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    Vec3 operator-(const Vec3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    Vec3 operator*(float s) const { return {x * s, y * s, z * s}; }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
};

inline float dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline Vec3 cross(const Vec3& a, const Vec3& b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

inline float length(const Vec3& v) {
    return std::sqrt(dot(v, v));
}

inline Vec3 normalize(const Vec3& v) {
    float len = length(v);
    if (len < 1e-6f) return {0.0f, 0.0f, 0.0f};
    return v * (1.0f / len);
}

struct Star {
    Vec3 pos;
    Vec3 vel;
    Vec3 acc;                 // Aceleração atual (necessária para Velocity Verlet - Fase 3)
    float brightness;         // Brilho base (0.45 a 1.0)
    float size;               // Multiplicador de tamanho
    float rColor, gColor, bColor; // Temperatura/cor espectral realista
    std::deque<Vec3> trail;   // Histórico de posições para rastros (Fase 2)
};

struct BlackHole {
    Vec3 pos;
    float mass;               // Massa M
    float spin;               // Spin adimensional a* in [0.0, 0.998] (Fase 3)
    float schwarzschildRadius;// Rs = 2GM / c^2
    float eventHorizonRadius; // Rh = Rs/2 * (1 + sqrt(1 - a*^2)) (Buraco Negro de Kerr)
    float photonSphereRadius; // Esfera de fótons aproximada
};

// ============================================================
// GLOBAL STATE
// ============================================================
std::vector<Star> stars;
BlackHole bh;

// Câmera 3D esférica com suavização (Fase 2)
float cameraYaw = 25.0f;          // Rotação horizontal (graus)
float cameraPitch = 22.0f;        // Inclinação vertical (graus)
float cameraDistance = 16.0f;     // Distância da câmera ao centro (zoom funcional)
float targetYaw = 25.0f;
float targetPitch = 22.0f;
float targetDistance = 16.0f;

// Controle de mouse
bool mouseDragging = false;
double lastMouseX = 0.0;
double lastMouseY = 0.0;

// Controles da simulação e UI
bool showInfo = true;
bool showTrails = true;
bool isPaused = false;
float timeScale = 1.0f;
int absorbedStarsCount = 0;

// ============================================================
// RELATIVISTIC ACCELERATION & FRAME DRAGGING (Fase 1 & Fase 3)
// ============================================================
Vec3 computeAcceleration(const Vec3& pos, const Vec3& vel) {
    Vec3 rVec = bh.pos - pos; // Vetor apontando da estrela para o buraco negro
    float r = length(rVec);
    float minR = bh.eventHorizonRadius * 0.85f;
    if (r < minR) r = minR;

    Vec3 rHat = rVec * (1.0f / r);

    // 1. Potencial Pseudo-Newtoniano de Paczynski-Wiita:
    // Reproduz com precisão a órbita circular estável mais interna (ISCO) da Relatividade Geral
    float denom = std::max(r - bh.schwarzschildRadius, minR * 0.5f);
    float gravMag = (G * bh.mass) / (denom * denom);
    Vec3 acc = rHat * gravMag;

    // 2. Correção Post-Newtoniana (1PN - precessão do periélio tipo Mercúrio/S2):
    // a_1PN ~ (G * M / (c^2 * r^3)) * ((4 * (GM/r) - v^2) * relPos + 4 * (relPos . v) * v)
    Vec3 relPos = pos - bh.pos; // Do centro para a estrela
    float v2 = dot(vel, vel);
    float rv = dot(relPos, vel);
    float pnFactor = (G * bh.mass) / (C_LIGHT * C_LIGHT * r * r * r);
    Vec3 acc1PN = (relPos * (4.0f * (G * bh.mass / r) - v2) + vel * (4.0f * rv)) * pnFactor;
    acc += acc1PN;

    // 3. Efeito de Frame Dragging (Arrasto de Referencial / Lense-Thirring - Fase 3):
    // Um buraco negro em rotação (spin J = a* * G * M^2 / c) arrasta o espaço-tempo ao redor do eixo Y.
    // A aceleração gravitomagnética é a_LT = v x B_g, com B_g = (2G / c^2 r^3) * [3(J.rHat)rHat - J]
    if (bh.spin > 0.001f) {
        Vec3 spinAxis = {0.0f, 1.0f, 0.0f};
        float Jmag = bh.spin * (G * bh.mass * bh.mass) / C_LIGHT;
        Vec3 Jvec = spinAxis * Jmag;

        Vec3 rUnit = relPos * (1.0f / r);
        float r3 = r * r * r;
        Vec3 B_g = (rUnit * (3.0f * dot(Jvec, rUnit)) - Jvec) * (2.0f * G / (C_LIGHT * C_LIGHT * r3));
        Vec3 accFrameDragging = cross(vel, B_g);
        acc += accFrameDragging;
    }

    return acc;
}

// ============================================================
// UPDATE BLACK HOLE DERIVED RADII (Fase 3)
// ============================================================
void updateBlackHoleProperties() {
    // Raio de Schwarzschild: Rs = 2 * G * M / c^2
    bh.schwarzschildRadius = (2.0f * G * bh.mass) / (C_LIGHT * C_LIGHT);

    // Raio do horizonte de eventos de Kerr: r+ = (Rs / 2) * (1 + sqrt(1 - a*^2))
    float clampedSpin = std::clamp(bh.spin, 0.0f, 0.998f);
    bh.spin = clampedSpin;
    float kerrFactor = 0.5f * (1.0f + std::sqrt(1.0f - clampedSpin * clampedSpin));
    bh.eventHorizonRadius = std::max(0.45f, bh.schwarzschildRadius * kerrFactor);

    // Esfera de fótons (aproximada para visualização)
    bh.photonSphereRadius = bh.eventHorizonRadius * 1.5f;
}

// ============================================================
// INITIALIZE BLACK HOLE
// ============================================================
void initBlackHole() {
    bh.pos = {0.0f, 0.0f, 0.0f};
    bh.mass = DEFAULT_BH_MASS;
    bh.spin = DEFAULT_BH_SPIN;
    updateBlackHoleProperties();
}

// ============================================================
// SPAWN / RESET SINGLE STAR IN STABLE 3D ORBIT (Fase 1 & Fase 3)
// ============================================================
void spawnStar(Star& s, std::mt19937& gen) {
    // Ajusta o raio mínimo dinamicamente conforme a massa atual (evita spawn dentro da ISCO/Rs)
    float minSpawnR = std::max(3.2f, bh.schwarzschildRadius * 1.45f);
    float maxSpawnR = std::max(13.5f, minSpawnR + 10.0f);

    // Fase 1: Distribuição esférica uniforme correta
    // theta in [0, 2*pi], cos(phi) in [-1, 1] para evitar acúmulo nos polos
    std::uniform_real_distribution<float> distTheta(0.0f, 2.0f * static_cast<float>(M_PI));
    std::uniform_real_distribution<float> distCosPhi(-1.0f, 1.0f);
    std::uniform_real_distribution<float> distRadius(minSpawnR, maxSpawnR);
    std::uniform_real_distribution<float> distBright(0.45f, 1.0f);
    std::uniform_real_distribution<float> distSize(1.5f, 3.6f);
    std::uniform_real_distribution<float> distEcc(0.92f, 1.06f); // Pequena excentricidade natural
    std::uniform_real_distribution<float> distTemp(0.0f, 1.0f);

    float theta = distTheta(gen);
    float cosPhi = distCosPhi(gen);
    // Concentra levemente próximo ao plano equatorial (disco galáctico), mantendo volume 3D
    cosPhi *= 0.65f;
    float sinPhi = std::sqrt(std::max(0.0f, 1.0f - cosPhi * cosPhi));
    float r = distRadius(gen);

    s.pos.x = r * sinPhi * std::cos(theta);
    s.pos.y = r * cosPhi;
    s.pos.z = r * sinPhi * std::sin(theta);

    // Fase 3: Cálculo exato da velocidade orbital 3D tangencial ao plano da órbita
    Vec3 radialDir = normalize(s.pos - bh.pos);
    Vec3 upAxis = {0.0f, 1.0f, 0.0f};
    if (std::abs(dot(radialDir, upAxis)) > 0.98f) {
        upAxis = {1.0f, 0.0f, 0.0f};
    }
    // Vetor tangencial puro (perpendicular ao raio e ao eixo polar -> órbita prógrada)
    Vec3 tangentDir = normalize(cross(upAxis, radialDir));

    // Velocidade circular relativística corrigida (Paczynski-Wiita: a = GM / (r - Rs)^2)
    // v_circ = sqrt(G * M * r) / (r - Rs)
    float effectiveR = std::max(r - bh.schwarzschildRadius, bh.eventHorizonRadius * 1.15f);
    float circularSpeed = std::sqrt(G * bh.mass * r) / effectiveR;

    // Aplica leve excentricidade para órbitas elípticas estáveis sem espiralar para fora
    float speed = circularSpeed * distEcc(gen);
    s.vel = tangentDir * speed;
    s.acc = computeAcceleration(s.pos, s.vel);

    s.brightness = distBright(gen);
    s.size = distSize(gen);

    // Espectro estelar (azul-branco quente, branco solar, alaranjado)
    float temp = distTemp(gen);
    if (temp < 0.25f) {
        s.rColor = 0.75f; s.gColor = 0.85f; s.bColor = 1.0f;  // Azul-branco
    } else if (temp < 0.75f) {
        s.rColor = 1.0f;  s.gColor = 0.97f; s.bColor = 0.90f; // Branco quente
    } else {
        s.rColor = 1.0f;  s.gColor = 0.80f; s.bColor = 0.62f; // Alaranjado
    }

    s.trail.clear();
    s.trail.push_back(s.pos);
}

void initStars(int count) {
    stars.clear();
    stars.resize(count);
    absorbedStarsCount = 0;

    std::random_device rd;
    std::mt19937 gen(rd());

    for (int i = 0; i < count; i++) {
        spawnStar(stars[i], gen);
    }
}

// ============================================================
// CAMERA BASIS & 3D PROJECTION HELPER (Fase 1 & Fase 2)
// ============================================================
struct CameraBasis {
    Vec3 eye;
    Vec3 forward;
    Vec3 right;
    Vec3 up;
    float fovScale;
};

CameraBasis getCameraBasis() {
    float yawRad = cameraYaw * static_cast<float>(M_PI) / 180.0f;
    float pitchRad = cameraPitch * static_cast<float>(M_PI) / 180.0f;

    CameraBasis cam;
    cam.eye.x = cameraDistance * std::cos(pitchRad) * std::sin(yawRad);
    cam.eye.y = cameraDistance * std::sin(pitchRad);
    cam.eye.z = cameraDistance * std::cos(pitchRad) * std::cos(yawRad);

    cam.forward = normalize(bh.pos - cam.eye);
    Vec3 worldUp = {0.0f, 1.0f, 0.0f};
    cam.right = normalize(cross(cam.forward, worldUp));
    cam.up = cross(cam.right, cam.forward);

    // Escala de projeção em pixels baseada na altura do framebuffer
    float fovRad = 50.0f * static_cast<float>(M_PI) / 180.0f;
    cam.fovScale = (SCR_HEIGHT * 0.5f) / std::tan(fovRad * 0.5f);
    return cam;
}

// Projeta um ponto 3D do mundo para coordenadas da câmera (x_cam, y_cam, depth)
bool worldToCamera(const Vec3& worldPos, const CameraBasis& cam, Vec3& camSpace) {
    Vec3 rel = worldPos - cam.eye;
    camSpace.x = dot(rel, cam.right);
    camSpace.y = dot(rel, cam.up);
    camSpace.z = dot(rel, cam.forward); // Profundidade ao longo do eixo de visão
    return camSpace.z > 0.1f;
}

// ============================================================
// ADVANCED GRAVITATIONAL LENSING (Fase 1 & Fase 3)
// Calcula o desvio relativístico real baseado no parâmetro de impacto b
// e no raio de Einstein (gera arcos gravitacionais e anéis de Einstein!)
// ============================================================
bool computeLensedScreenPosition(
    const Vec3& starWorldPos,
    const CameraBasis& cam,
    float& outScreenX,
    float& outScreenY,
    float& outDepth,
    float& outMagnification
) {
    Vec3 starCam;
    if (!worldToCamera(starWorldPos, cam, starCam)) {
        return false; // Atrás da câmera
    }

    Vec3 bhCam;
    worldToCamera(bh.pos, cam, bhCam);

    outDepth = starCam.z;
    outMagnification = 1.0f;

    // Coordenadas projetadas sem lente (no plano da tela centrado em 0,0)
    float projX = (starCam.x / starCam.z) * cam.fovScale;
    float projY = (starCam.y / starCam.z) * cam.fovScale;

    // A lente gravitacional só ocorre se a estrela estiver ATRÁS do buraco negro
    // em relação ao observador (starCam.z > bhCam.z)
    if (starCam.z > bhCam.z + 0.05f) {
        // Parâmetro de impacto angular (distância angular entre a estrela e o centro do BH)
        float thetaSx = starCam.x / starCam.z;
        float thetaSy = starCam.y / starCam.z;
        float beta = std::sqrt(thetaSx * thetaSx + thetaSy * thetaSy); // Ângulo fonte-lente

        // Raio de Einstein angular: theta_E = sqrt( (4GM/c^2) * (D_ls / (D_l * D_s)) )
        float D_l = std::max(bhCam.z, 0.5f);
        float D_s = starCam.z;
        float D_ls = D_s - D_l;

        float thetaE_sq = (2.0f * bh.schwarzschildRadius) * (D_ls / (D_l * D_s));
        float thetaE = std::sqrt(std::max(thetaE_sq, 0.0f));

        // Equação da lente gravitacional de Einstein:
        // theta_+ = 0.5 * (beta + sqrt(beta^2 + 4 * theta_E^2))
        // Quando beta -> 0, theta_+ -> theta_E (forma o Anel de Einstein ao redor da sombra!)
        float safeBeta = std::max(beta, 1e-4f);
        float thetaImage = 0.5f * (safeBeta + std::sqrt(safeBeta * safeBeta + 4.0f * thetaE_sq));

        // Assimetria sutil de Kerr (frame-dragging desloca levemente a imagem no sentido do spin)
        float kerrShift = bh.spin * 0.12f * thetaE * (thetaE / (safeBeta + thetaE));

        float scaleRatio = thetaImage / safeBeta;
        float lensedThetaX = thetaSx * scaleRatio - (thetaSy / safeBeta) * kerrShift;
        float lensedThetaY = thetaSy * scaleRatio;

        projX = lensedThetaX * cam.fovScale;
        projY = lensedThetaY * cam.fovScale;

        // Magnificação gravitacional (estrelas alinhadas atrás do BH ficam mais brilhantes)
        float u = safeBeta / std::max(thetaE, 1e-4f);
        float mag = (u * u + 2.0f) / (u * std::sqrt(u * u + 4.0f));
        outMagnification = std::clamp(mag, 1.0f, 3.2f);
    }

    // Fase 1: Coordenadas de tela consistentes (centro da tela em SCR_WIDTH/2, SCR_HEIGHT/2)
    outScreenX = SCR_WIDTH * 0.5f + projX;
    outScreenY = SCR_HEIGHT * 0.5f + projY;
    return true;
}

// ============================================================
// RENDER BACKGROUND REFERENCE GRID (Fase 2)
// ============================================================
void renderSubtleReferenceGrid(const CameraBasis& cam) {
    // Desenha anéis orbitais sutis no plano equatorial para dar noção de escala e inclinação 3D
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glLineWidth(1.0f);

    float radii[] = {3.0f, 6.0f, 9.0f, 12.0f};
    int segments = 96;

    for (float r : radii) {
        glBegin(GL_LINE_STRIP);
        for (int i = 0; i <= segments; i++) {
            float angle = (2.0f * static_cast<float>(M_PI) * i) / segments;
            Vec3 pWorld = {r * std::cos(angle), 0.0f, r * std::sin(angle)};
            Vec3 pCam;
            if (worldToCamera(pWorld, cam, pCam)) {
                float sx = SCR_WIDTH * 0.5f + (pCam.x / pCam.z) * cam.fovScale;
                float sy = SCR_HEIGHT * 0.5f + (pCam.y / pCam.z) * cam.fovScale;
                glColor4f(0.22f, 0.28f, 0.42f, 0.14f);
                glVertex2f(sx, sy);
            }
        }
        glEnd();
    }
}

// ============================================================
// RENDER BLACK HOLE & ACCRETION DISK (Fase 1 & Fase 2)
// Disco de acreção fora do horizonte com gradiente térmico Doppler,
// decaimento radial suave e sem fendas na transição frente/trás.
// ============================================================
void renderAccretionDiskHalf(const CameraBasis& cam, bool backHalf) {
    // O disco de acreção fica fora do horizonte de eventos: de 1.35 * Rh até 4.8 * Rh
    float innerR = bh.eventHorizonRadius * 1.35f;
    float outerR = bh.eventHorizonRadius * 4.8f;

    int radialRings = 18;
    int angularSegs = 128;
    float time = static_cast<float>(glfwGetTime());

    Vec3 bhCam;
    worldToCamera(bh.pos, cam, bhCam);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE); // Blending aditivo para brilho plasmático

    for (int rIdx = 0; rIdx < radialRings; rIdx++) {
        float t0 = static_cast<float>(rIdx) / radialRings;
        float t1 = static_cast<float>(rIdx + 1) / radialRings;
        float r0 = innerR + (outerR - innerR) * t0;
        float r1 = innerR + (outerR - innerR) * t1;

        bool stripOpen = false;
        for (int aIdx = 0; aIdx <= angularSegs; aIdx++) {
            float angle = (2.0f * static_cast<float>(M_PI) * aIdx) / angularSegs;
            float nextAngle = (2.0f * static_cast<float>(M_PI) * (aIdx + 1)) / angularSegs;

            // Posição 3D no plano equatorial (XZ)
            Vec3 p0World = {r0 * std::cos(angle), 0.0f, r0 * std::sin(angle)};
            Vec3 p1World = {r1 * std::cos(angle), 0.0f, r1 * std::sin(angle)};

            Vec3 p0Cam, p1Cam;
            if (!worldToCamera(p0World, cam, p0Cam) || !worldToCamera(p1World, cam, p1Cam)) {
                if (stripOpen) {
                    glEnd();
                    stripOpen = false;
                }
                continue;
            }

            // Verifica profundidade no ponto médio do segmento para evitar fenda na transição
            float midAngle = 0.5f * (angle + nextAngle);
            Vec3 midWorld = {0.5f * (r0 + r1) * std::cos(midAngle), 0.0f, 0.5f * (r0 + r1) * std::sin(midAngle)};
            Vec3 midCam;
            worldToCamera(midWorld, cam, midCam);

            bool segBehind = (midCam.z > bhCam.z);
            bool vertexBehind = (p0Cam.z > bhCam.z);
            bool includeVertex = (vertexBehind == backHalf) || (segBehind == backHalf);

            if (!includeVertex) {
                if (stripOpen) {
                    glEnd();
                    stripOpen = false;
                }
                continue;
            }

            if (!stripOpen) {
                glBegin(GL_QUAD_STRIP);
                stripOpen = true;
            }

            // Velocidade tangencial do gás no disco (rotação kepleriana)
            Vec3 tangent = {-std::sin(angle), 0.0f, std::cos(angle)};
            Vec3 toCam = normalize(cam.eye - p0World);
            // Efeito Doppler relativístico (beaming): lado que vem em direção à câmera brilha mais
            float doppler = dot(tangent, toCam); // [-1, 1]
            float beaming = 1.0f + 0.45f * doppler;

            // Turbulência / espirais animadas no plasma
            float spiralPhase0 = angle * 3.0f - time * (2.5f / (0.6f + t0)) + t0 * 6.0f;
            float turb0 = 0.82f + 0.18f * std::sin(spiralPhase0) * std::cos(angle * 5.0f + time * 1.7f);

            float spiralPhase1 = angle * 3.0f - time * (2.5f / (0.6f + t1)) + t1 * 6.0f;
            float turb1 = 0.82f + 0.18f * std::sin(spiralPhase1) * std::cos(angle * 5.0f + time * 1.7f);

            // Perfil de temperatura radial contínuo (borda interna quente -> externa transparente)
            float heat0 = std::max(0.0f, 1.0f - t0);
            float heat1 = std::max(0.0f, 1.0f - t1);

            float intensity0 = std::pow(heat0, 1.35f) * beaming * turb0;
            float intensity1 = std::pow(heat1, 1.35f) * beaming * turb1;

            float rCol0 = std::clamp(1.15f * intensity0 + 0.25f * heat0, 0.0f, 1.0f);
            float gCol0 = std::clamp(0.68f * intensity0 * heat0 + 0.12f * doppler * heat0, 0.0f, 1.0f);
            float bCol0 = std::clamp(0.35f * std::pow(heat0, 2.5f) * beaming, 0.0f, 1.0f);
            float alpha0 = std::clamp(0.42f * std::pow(heat0, 1.15f) * turb0, 0.0f, 0.65f);

            float rCol1 = std::clamp(1.15f * intensity1 + 0.25f * heat1, 0.0f, 1.0f);
            float gCol1 = std::clamp(0.68f * intensity1 * heat1 + 0.12f * doppler * heat1, 0.0f, 1.0f);
            float bCol1 = std::clamp(0.35f * std::pow(heat1, 2.5f) * beaming, 0.0f, 1.0f);
            float alpha1 = std::clamp(0.42f * std::pow(heat1, 1.15f) * turb1, 0.0f, 0.65f);

            float sx0 = SCR_WIDTH * 0.5f + (p0Cam.x / p0Cam.z) * cam.fovScale;
            float sy0 = SCR_HEIGHT * 0.5f + (p0Cam.y / p0Cam.z) * cam.fovScale;
            float sx1 = SCR_WIDTH * 0.5f + (p1Cam.x / p1Cam.z) * cam.fovScale;
            float sy1 = SCR_HEIGHT * 0.5f + (p1Cam.y / p1Cam.z) * cam.fovScale;

            glColor4f(rCol0, gCol0, bCol0, alpha0);
            glVertex2f(sx0, sy0);

            glColor4f(rCol1, gCol1, bCol1, alpha1);
            glVertex2f(sx1, sy1);
        }
        if (stripOpen) {
            glEnd();
        }
    }

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void renderEventHorizonAndPhotonRing(const CameraBasis& cam) {
    Vec3 bhCam;
    if (!worldToCamera(bh.pos, cam, bhCam)) return;

    float centerX = SCR_WIDTH * 0.5f + (bhCam.x / bhCam.z) * cam.fovScale;
    float centerY = SCR_HEIGHT * 0.5f + (bhCam.y / bhCam.z) * cam.fovScale;

    // Raio aparente em pixels da sombra do buraco negro
    float shadowWorldRadius = bh.eventHorizonRadius * 1.45f;
    float screenShadowRadius = (shadowWorldRadius / bhCam.z) * cam.fovScale;
    float screenPhotonRingRadius = screenShadowRadius * 1.06f;

    int segments = 128;

    // 1. Halo luminoso do anel de fótons (borda da sombra gravitacional)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++) {
        float angle = (2.0f * static_cast<float>(M_PI) * i) / segments;
        float cosA = std::cos(angle);
        float sinA = std::sin(angle);

        // Assimetria sutil de brilho causada pelo spin de Kerr
        float spinGlow = 1.0f + 0.3f * bh.spin * (-cosA);

        glColor4f(std::min(1.0f, 1.0f * spinGlow), std::min(1.0f, 0.72f * spinGlow), 0.35f, 0.85f);
        glVertex2f(centerX + cosA * screenShadowRadius * 0.98f,
                   centerY + sinA * screenShadowRadius * 0.98f);

        glColor4f(1.0f, 0.45f, 0.12f, 0.0f);
        glVertex2f(centerX + cosA * (screenPhotonRingRadius * 1.18f),
                   centerY + sinA * (screenPhotonRingRadius * 1.18f));
    }
    glEnd();

    // 2. Sombra do Horizonte de Eventos (círculo negro absoluto)
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.0f, 0.0f, 0.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(centerX, centerY);
    for (int i = 0; i <= segments; i++) {
        float angle = (2.0f * static_cast<float>(M_PI) * i) / segments;
        glVertex2f(centerX + std::cos(angle) * screenShadowRadius,
                   centerY + std::sin(angle) * screenShadowRadius);
    }
    glEnd();
}

// ============================================================
// RENDER STARS & TRAILS (Fase 1, Fase 2 & Fase 3)
// ============================================================
void renderStarsAndTrails(const CameraBasis& cam, bool renderBehindBH) {
    Vec3 bhCam;
    worldToCamera(bh.pos, cam, bhCam);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    for (const auto& s : stars) {
        // Renderiza os segmentos do rastro orbital respeitando a profundidade de cada ponto
        // e interrompendo o strip se houver salto angular da lente gravitacional
        if (showTrails && s.trail.size() >= 2) {
            glLineWidth(1.3f);
            size_t n = s.trail.size();
            bool stripActive = false;
            float prevSx = 0.0f;
            float prevSy = 0.0f;

            for (size_t idx = 0; idx < n; idx++) {
                float sx, sy, depth, mag;
                if (!computeLensedScreenPosition(s.trail[idx], cam, sx, sy, depth, mag)) {
                    if (stripActive) {
                        glEnd();
                        stripActive = false;
                    }
                    continue;
                }

                bool ptBehind = (depth > bhCam.z);
                if (ptBehind != renderBehindBH) {
                    if (stripActive) {
                        glEnd();
                        stripActive = false;
                    }
                    continue;
                }

                // Evita linhas atravessando a tela quando a imagem salta pelo Anel de Einstein
                if (stripActive) {
                    float dx = sx - prevSx;
                    float dy = sy - prevSy;
                    if (dx * dx + dy * dy > 14400.0f) { // > 120 px de salto
                        glEnd();
                        stripActive = false;
                    }
                }

                if (!stripActive) {
                    glBegin(GL_LINE_STRIP);
                    stripActive = true;
                }

                float t = static_cast<float>(idx) / static_cast<float>(n - 1);
                float alpha = t * t * 0.48f * s.brightness;
                glColor4f(s.rColor, s.gColor, s.bColor, alpha);
                glVertex2f(sx, sy);

                prevSx = sx;
                prevSy = sy;
            }
            if (stripActive) {
                glEnd();
            }
        }

        // Renderiza o corpo da estrela na passagem de profundidade correspondente
        Vec3 starCam;
        if (!worldToCamera(s.pos, cam, starCam)) continue;

        bool isBehind = (starCam.z > bhCam.z);
        if (isBehind != renderBehindBH) continue;

        float screenX, screenY, depth, magnification;
        if (!computeLensedScreenPosition(s.pos, cam, screenX, screenY, depth, magnification)) {
            continue;
        }

        // Tamanho aparente proporcional à distância da câmera e magnificação da lente
        float distanceScale = 12.0f / std::max(depth, 1.5f);
        float pointSize = std::clamp(s.size * distanceScale * std::sqrt(magnification), 1.5f, 11.0f);

        float bright = std::clamp(s.brightness * (0.75f + 0.25f * magnification), 0.2f, 1.0f);

        // Halo suave ao redor da estrela
        glPointSize(pointSize * 2.1f);
        glBegin(GL_POINTS);
        glColor4f(s.rColor, s.gColor, s.bColor, bright * 0.25f);
        glVertex2f(screenX, screenY);
        glEnd();

        // Núcleo da estrela
        glPointSize(pointSize);
        glBegin(GL_POINTS);
        glColor4f(
            std::min(1.0f, s.rColor * bright * 1.15f),
            std::min(1.0f, s.gColor * bright * 1.15f),
            std::min(1.0f, s.bColor * bright * 1.15f),
            1.0f
        );
        glVertex2f(screenX, screenY);
        glEnd();
    }
}

// ============================================================
// VECTOR BITMAP FONT RENDERER FOR ON-SCREEN HUD (Fase 2)
// Renderiza texto nítido na tela sem depender de fontes externas!
// ============================================================
struct Glyph5x7 {
    char ch;
    unsigned char rows[7];
};

static const Glyph5x7 FONT_5X7[] = {
    {' ', {0,0,0,0,0,0,0}},
    {':', {0,4,4,0,4,4,0}},
    {'.', {0,0,0,0,0,6,6}},
    {',', {0,0,0,0,0,4,8}},
    {'-', {0,0,0,14,0,0,0}},
    {'+', {0,4,4,31,4,4,0}},
    {'/', {1,2,2,4,8,8,16}},
    {'|', {4,4,4,4,4,4,4}},
    {'(', {2,4,8,8,8,4,2}},
    {')', {8,4,2,2,2,4,8}},
    {'[', {14,8,8,8,8,8,14}},
    {']', {14,2,2,2,2,2,14}},
    {'=', {0,0,31,0,31,0,0}},
    {'*', {0,10,4,31,4,10,0}},
    {'0', {14,17,19,21,25,17,14}},
    {'1', {4,12,4,4,4,4,14}},
    {'2', {14,17,1,2,4,8,31}},
    {'3', {31,2,4,2,1,17,14}},
    {'4', {2,6,10,18,31,2,2}},
    {'5', {31,16,30,1,1,17,14}},
    {'6', {6,8,16,30,17,17,14}},
    {'7', {31,1,2,4,8,8,8}},
    {'8', {14,17,17,14,17,17,14}},
    {'9', {14,17,17,15,1,2,12}},
    {'A', {14,17,17,31,17,17,17}},
    {'B', {30,17,17,30,17,17,30}},
    {'C', {14,17,16,16,16,17,14}},
    {'D', {28,18,17,17,17,18,28}},
    {'E', {31,16,16,30,16,16,31}},
    {'F', {31,16,16,30,16,16,16}},
    {'G', {14,17,16,23,17,17,15}},
    {'H', {17,17,17,31,17,17,17}},
    {'I', {14,4,4,4,4,4,14}},
    {'J', {7,2,2,2,2,18,12}},
    {'K', {17,18,20,24,20,18,17}},
    {'L', {16,16,16,16,16,16,31}},
    {'M', {17,27,21,21,17,17,17}},
    {'N', {17,17,25,21,19,17,17}},
    {'O', {14,17,17,17,17,17,14}},
    {'P', {30,17,17,30,16,16,16}},
    {'Q', {14,17,17,17,21,18,13}},
    {'R', {30,17,17,30,20,18,17}},
    {'S', {15,16,16,14,1,1,30}},
    {'T', {31,4,4,4,4,4,4}},
    {'U', {17,17,17,17,17,17,14}},
    {'V', {17,17,17,17,17,10,4}},
    {'W', {17,17,17,21,21,27,17}},
    {'X', {17,17,10,4,10,17,17}},
    {'Y', {17,17,10,4,4,4,4}},
    {'Z', {31,1,2,4,8,16,31}}
};

const unsigned char* getGlyphRows(char c) {
    char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    for (const auto& g : FONT_5X7) {
        if (g.ch == upper) return g.rows;
    }
    return FONT_5X7[0].rows;
}

void drawText2D(float x, float y, float scale, const std::string& text) {
    float cursorX = x;
    glBegin(GL_QUADS);
    for (char c : text) {
        const unsigned char* rows = getGlyphRows(c);
        for (int row = 0; row < 7; row++) {
            unsigned char bits = rows[row];
            for (int col = 0; col < 5; col++) {
                if (bits & (1 << (4 - col))) {
                    // Em OpenGL com glOrtho(0, W, 0, H), Y cresce para cima, então invertemos row
                    float px = cursorX + col * scale;
                    float py = y - row * scale;
                    glVertex2f(px, py);
                    glVertex2f(px + scale, py);
                    glVertex2f(px + scale, py - scale);
                    glVertex2f(px, py - scale);
                }
            }
        }
        cursorX += 6.0f * scale;
    }
    glEnd();
}

// ============================================================
// RENDER HUD INFO PANEL (Fase 2 & Fase 3)
// ============================================================
void renderInfoPanel(float currentFPS) {
    if (!showInfo) return;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float panelX = 16.0f;
    float panelTop = SCR_HEIGHT - 16.0f;
    float panelW = 390.0f;
    float panelH = 290.0f;

    // Fundo translúcido do painel
    glColor4f(0.04f, 0.06f, 0.11f, 0.78f);
    glBegin(GL_QUADS);
    glVertex2f(panelX, panelTop);
    glVertex2f(panelX + panelW, panelTop);
    glVertex2f(panelX + panelW, panelTop - panelH);
    glVertex2f(panelX, panelTop - panelH);
    glEnd();

    // Borda sutil azul-ciano
    glLineWidth(1.2f);
    glColor4f(0.28f, 0.52f, 0.85f, 0.65f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(panelX, panelTop);
    glVertex2f(panelX + panelW, panelTop);
    glVertex2f(panelX + panelW, panelTop - panelH);
    glVertex2f(panelX, panelTop - panelH);
    glEnd();

    float textX = panelX + 14.0f;
    float textY = panelTop - 16.0f;
    float lineStep = 20.0f;
    float scale = 2.0f;

    glColor4f(0.45f, 0.80f, 1.0f, 1.0f);
    drawText2D(textX, textY, 2.2f, "SIMULACAO BURACO NEGRO (KERR)");
    textY -= lineStep * 1.35f;

    auto formatLine = [](const std::string& label, float val, int prec = 2) {
        std::ostringstream oss;
        oss << label << std::fixed << std::setprecision(prec) << val;
        return oss.str();
    };

    glColor4f(0.92f, 0.94f, 0.98f, 0.95f);
    drawText2D(textX, textY, scale, formatLine("MASSA (M):        ", bh.mass, 1)); textY -= lineStep;
    drawText2D(textX, textY, scale, formatLine("SPIN KERR (A*):   ", bh.spin, 2)); textY -= lineStep;
    drawText2D(textX, textY, scale, formatLine("RAIO HORIZONTE:   ", bh.eventHorizonRadius, 2)); textY -= lineStep;
    drawText2D(textX, textY, scale, formatLine("ZOOM / DISTANCIA: ", cameraDistance, 1)); textY -= lineStep;

    std::ostringstream starsOss;
    starsOss << "ESTRELAS ATIVAS:  " << stars.size() << " (ABS: " << absorbedStarsCount << ")";
    drawText2D(textX, textY, scale, starsOss.str()); textY -= lineStep;

    std::ostringstream fpsOss;
    fpsOss << "FPS: " << static_cast<int>(currentFPS)
           << "  |  ESTADO: " << (isPaused ? "PAUSADO" : "ATIVO");
    drawText2D(textX, textY, scale, fpsOss.str()); textY -= lineStep * 1.3f;

    glColor4f(0.68f, 0.78f, 0.92f, 0.9f);
    float ctrlScale = 1.7f;
    float ctrlStep = 17.5f;
    drawText2D(textX, textY, ctrlScale, "[WASD / MOUSE] ROTACIONAR CAMERA"); textY -= ctrlStep;
    drawText2D(textX, textY, ctrlScale, "[SETAS / SCROLL] ZOOM IN/OUT"); textY -= ctrlStep;
    drawText2D(textX, textY, ctrlScale, "[Q / E] DIMINUIR / AUMENTAR MASSA"); textY -= ctrlStep;
    drawText2D(textX, textY, ctrlScale, "[Z / X] DIMINUIR / AUMENTAR SPIN"); textY -= ctrlStep;
    drawText2D(textX, textY, ctrlScale, "[T] RASTROS   [P] PAUSAR   [R] RESET"); textY -= ctrlStep;
    drawText2D(textX, textY, ctrlScale, "[ESPACO] OCULTAR PAINEL    [ESC] SAIR");
}

// ============================================================
// PHYSICS UPDATE (Predictor-Corrector Velocity Verlet - Fase 1 & Fase 3)
// ============================================================
void updatePhysics(float deltaTime) {
    if (isPaused) return;

    // Sub-stepping garante órbitas altamente estáveis mesmo perto do buraco negro (Fase 3)
    const int subSteps = 4;
    float dt = (deltaTime * timeScale) / static_cast<float>(subSteps);

    static std::mt19937 gen(42);

    for (int step = 0; step < subSteps; step++) {
        for (size_t i = 0; i < stars.size(); i++) {
            Star& s = stars[i];

            // Garante aceleração inicial válida
            if (length(s.acc) == 0.0f) {
                s.acc = computeAcceleration(s.pos, s.vel);
            }

            // Predictor-Corrector Velocity Verlet (mantém 2ª ordem mesmo com forças dependentes de v):
            // 1. x(t + dt) = x(t) + v(t)*dt + 0.5*a(t)*dt^2
            s.pos += s.vel * dt + s.acc * (0.5f * dt * dt);

            // 2. Velocidade predita v_pred(t + dt) = v(t) + a(t)*dt para termos 1PN e Lense-Thirring
            Vec3 predVel = s.vel + s.acc * dt;
            Vec3 newAcc = computeAcceleration(s.pos, predVel);

            // 3. v(t + dt) = v(t) + 0.5*(a(t) + a(t + dt))*dt e atualização final de a(t + dt)
            s.vel += (s.acc + newAcc) * (0.5f * dt);
            s.acc = computeAcceleration(s.pos, s.vel);

            // Verifica captura pelo horizonte de eventos ou escape extremo
            float dist = length(s.pos - bh.pos);
            if (dist <= bh.eventHorizonRadius * 1.05f) {
                absorbedStarsCount++;
                spawnStar(s, gen);
            } else if (dist > 35.0f) {
                // Reposiciona estrelas que escaparam muito longe para manter o campo ativo
                spawnStar(s, gen);
            }
        }
    }

    // Atualiza rastros das estrelas (Fase 2)
    for (auto& s : stars) {
        if (s.trail.empty() || length(s.pos - s.trail.back()) > 0.08f) {
            s.trail.push_back(s.pos);
            if (s.trail.size() > MAX_TRAIL_LENGTH) {
                s.trail.pop_front();
            }
        }
    }
}

// ============================================================
// SMOOTH CAMERA INTERPOLATION (Fase 2)
// ============================================================
void updateCamera(float deltaTime) {
    float smoothFactor = 1.0f - std::exp(-12.0f * deltaTime);
    cameraYaw += (targetYaw - cameraYaw) * smoothFactor;
    cameraPitch += (targetPitch - cameraPitch) * smoothFactor;
    cameraDistance += (targetDistance - cameraDistance) * smoothFactor;
}

// ============================================================
// MAIN RENDER FUNCTION (Fase 1 & Fase 2)
// ============================================================
void renderScene(float currentFPS) {
    glClear(GL_COLOR_BUFFER_BIT);

    // Fase 1: Projeção ortográfica padronizada em coordenadas de pixel [0, W] x [0, H]
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, static_cast<double>(SCR_WIDTH),
            0.0, static_cast<double>(SCR_HEIGHT),
            -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    CameraBasis cam = getCameraBasis();

    // 1. Grade orbital de referência sutil
    renderSubtleReferenceGrid(cam);

    // 2. Estrelas e rastros atrás do buraco negro (sofrem lente gravitacional!)
    renderStarsAndTrails(cam, true);

    // 3. Metade traseira do disco de acreção (atrás da sombra do buraco negro)
    renderAccretionDiskHalf(cam, true);

    // 4. Sombra do horizonte de eventos e anel de fótons
    renderEventHorizonAndPhotonRing(cam);

    // 5. Metade frontal do disco de acreção (passa na frente da sombra)
    renderAccretionDiskHalf(cam, false);

    // 6. Estrelas e rastros na frente do buraco negro
    renderStarsAndTrails(cam, false);

    // 7. Painel HUD informativo na tela
    renderInfoPanel(currentFPS);
}

// ============================================================
// GLFW CALLBACKS (Fase 2 & Fase 3)
// ============================================================
void framebufferSizeCallback(GLFWwindow* /*window*/, int width, int height) {
    if (width <= 0 || height <= 0) return;
    SCR_WIDTH = width;
    SCR_HEIGHT = height;
    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
}

void scrollCallback(GLFWwindow* /*window*/, double /*xoffset*/, double yoffset) {
    targetDistance -= static_cast<float>(yoffset) * 1.1f;
    targetDistance = std::clamp(targetDistance, 3.5f, 45.0f);
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int /*mods*/) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            mouseDragging = true;
            glfwGetCursorPos(window, &lastMouseX, &lastMouseY);
        } else if (action == GLFW_RELEASE) {
            mouseDragging = false;
        }
    }
}

void cursorPosCallback(GLFWwindow* /*window*/, double xpos, double ypos) {
    if (!mouseDragging) return;
    double dx = xpos - lastMouseX;
    double dy = ypos - lastMouseY;
    lastMouseX = xpos;
    lastMouseY = ypos;

    targetYaw -= static_cast<float>(dx) * 0.35f;
    targetPitch += static_cast<float>(dy) * 0.35f;
    targetPitch = std::clamp(targetPitch, -85.0f, 85.0f);
}

void keyCallback(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/) {
    if (action == GLFW_PRESS || action == GLFW_REPEAT) {
        switch (key) {
            // Câmera (Fase 2)
            case GLFW_KEY_W:
                targetPitch = std::clamp(targetPitch + 2.5f, -85.0f, 85.0f);
                break;
            case GLFW_KEY_S:
                targetPitch = std::clamp(targetPitch - 2.5f, -85.0f, 85.0f);
                break;
            case GLFW_KEY_A:
                targetYaw -= 3.0f;
                break;
            case GLFW_KEY_D:
                targetYaw += 3.0f;
                break;
            case GLFW_KEY_UP:
                targetDistance = std::clamp(targetDistance - 0.8f, 3.5f, 45.0f);
                break;
            case GLFW_KEY_DOWN:
                targetDistance = std::clamp(targetDistance + 0.8f, 3.5f, 45.0f);
                break;

            // Parâmetros físicos em tempo real (Fase 3)
            case GLFW_KEY_Q:
                bh.mass = std::clamp(bh.mass - 10.0f, 30.0f, 350.0f);
                updateBlackHoleProperties();
                break;
            case GLFW_KEY_E:
                bh.mass = std::clamp(bh.mass + 10.0f, 30.0f, 350.0f);
                updateBlackHoleProperties();
                break;
            case GLFW_KEY_Z:
                bh.spin = std::clamp(bh.spin - 0.05f, 0.0f, 0.998f);
                updateBlackHoleProperties();
                break;
            case GLFW_KEY_X:
                bh.spin = std::clamp(bh.spin + 0.05f, 0.0f, 0.998f);
                updateBlackHoleProperties();
                break;

            // Controles de visualização e fluxo
            case GLFW_KEY_T:
                if (action == GLFW_PRESS) showTrails = !showTrails;
                break;
            case GLFW_KEY_P:
                if (action == GLFW_PRESS) isPaused = !isPaused;
                break;
            case GLFW_KEY_SPACE:
                if (action == GLFW_PRESS) showInfo = !showInfo;
                break;
            case GLFW_KEY_R:
                if (action == GLFW_PRESS) {
                    isPaused = false;
                    initBlackHole();
                    initStars(DEFAULT_STAR_COUNT);
                    targetYaw = 25.0f;
                    targetPitch = 22.0f;
                    targetDistance = 16.0f;
                }
                break;
            case GLFW_KEY_ESCAPE:
                glfwSetWindowShouldClose(window, GLFW_TRUE);
                break;
        }
    }
}

// ============================================================
// MAIN
// ============================================================
int main() {
    if (!glfwInit()) {
        std::cerr << "Erro ao inicializar GLFW." << std::endl;
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(
        SCR_WIDTH,
        SCR_HEIGHT,
        "Black Hole Simulation - Kerr & Gravitational Lensing",
        nullptr,
        nullptr
    );
    if (!window) {
        std::cerr << "Erro ao criar janela GLFW." << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // V-Sync para estabilidade de frame time

    // Sincroniza dimensões reais do framebuffer (suporte HiDPI / Retina / escala Windows)
    glfwGetFramebufferSize(window, &SCR_WIDTH, &SCR_HEIGHT);

    // Registro de callbacks
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetKeyCallback(window, keyCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);

    // Estado inicial do OpenGL
    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
    glClearColor(0.015f, 0.018f, 0.035f, 1.0f);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    // Inicializa física e estrelas
    initBlackHole();
    initStars(DEFAULT_STAR_COUNT);

    // Fase 1: Inicializa previousFrame com glfwGetTime() antes do loop principal
    double previousFrame = glfwGetTime();
    float smoothedFPS = 60.0f;

    while (!glfwWindowShouldClose(window)) {
        double currentFrame = glfwGetTime();
        float deltaTime = static_cast<float>(currentFrame - previousFrame);
        previousFrame = currentFrame;

        // Proteção contra saltos grandes de frame (ex: ao mover/redimensionar janela)
        if (deltaTime <= 0.0f) deltaTime = 0.001f;
        if (deltaTime > 0.05f) deltaTime = 0.05f;

        float instantFPS = 1.0f / deltaTime;
        smoothedFPS = smoothedFPS * 0.92f + instantFPS * 0.08f;

        updateCamera(deltaTime);
        updatePhysics(deltaTime);
        renderScene(smoothedFPS);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
