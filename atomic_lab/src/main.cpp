#include "atomic_lab/core/AtomState.hpp"
#include "atomic_lab/core/ElementDatabase.hpp"
#include "atomic_lab/core/ExperimentHistory.hpp"
#include "atomic_lab/core/VariationAnalyzer.hpp"
#include "atomic_lab/render/AtomRenderer.hpp"
#include "atomic_lab/render/AtomSimulationView.hpp"
#include "atomic_lab/render/Camera3D.hpp"
#include "atomic_lab/ui/ControlPanel.hpp"
#include "atomic_lab/ui/HistoryPanel.hpp"
#include "atomic_lab/ui/HudOverlay.hpp"
#include "atomic_lab/ui/PeriodicTablePanel.hpp"
#include "atomic_lab/ui/ScientificInfoPanel.hpp"
#include "atomic_lab/ui/Theme.hpp"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <iostream>

namespace {

atomic_lab::render::Camera3D* gCamera = nullptr;

void scrollCallback(GLFWwindow* /*window*/, double /*xoffset*/, double yoffset) {
    if (ImGui::GetIO().WantCaptureMouse) return;
    if (gCamera) {
        gCamera->zoom(static_cast<float>(yoffset));
    }
}

} // namespace

int main() {
    if (!glfwInit()) {
        std::cerr << "Falha ao inicializar GLFW.\n";
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);

    GLFWwindow* window = glfwCreateWindow(1600, 960, "Atomic Lab — Simulador Interativo de Átomos", nullptr, nullptr);
    if (!window) {
        std::cerr << "Falha ao criar janela GLFW.\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cerr << "Falha ao inicializar GLAD.\n";
        glfwTerminate();
        return 1;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    atomic_lab::ui::Theme::applyScientificDarkTheme();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    atomic_lab::render::Camera3D camera;
    gCamera = &camera;
    glfwSetScrollCallback(window, scrollCallback);

    atomic_lab::render::AtomRenderer renderer;
    if (!renderer.initialize()) {
        std::cerr << "Falha ao inicializar AtomRenderer.\n";
        return 1;
    }

    // Estado inicial: Carbono-12 (Z=6, N=6, e-=6)
    auto carbon = atomic_lab::core::ElementDatabase::instance().findByAtomicNumber(6);
    atomic_lab::core::AtomState initialAtom = carbon ? atomic_lab::core::AtomState(*carbon)
                                                     : atomic_lab::core::AtomState(6, 6, 6);
    atomic_lab::core::ExperimentHistory history(initialAtom);

    atomic_lab::render::AtomSimulationView simView;
    atomic_lab::ui::HudOverlay hudOverlay;
    atomic_lab::ui::PeriodicTablePanel periodicTablePanel;
    atomic_lab::ui::ControlPanel controlPanel;
    atomic_lab::ui::ScientificInfoPanel infoPanel;
    atomic_lab::ui::HistoryPanel historyPanel;

    double lastTime = glfwGetTime();
    double lastMouseX = 0.0;
    double lastMouseY = 0.0;
    bool draggingOrbit = false;
    bool draggingPan = false;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        double now = glfwGetTime();
        float dt = static_cast<float>(now - lastTime);
        lastTime = now;

        // Controles de câmera 3D fora da UI
        if (!io.WantCaptureMouse) {
            double mx, my;
            glfwGetCursorPos(window, &mx, &my);
            float dx = static_cast<float>(mx - lastMouseX);
            float dy = static_cast<float>(my - lastMouseY);

            if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
                if (draggingOrbit) camera.orbit(dx * 0.008f, dy * 0.008f);
                draggingOrbit = true;
            } else {
                draggingOrbit = false;
            }

            if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
                if (draggingPan) camera.pan(dx, dy);
                draggingPan = true;
            } else {
                draggingPan = false;
            }

            lastMouseX = mx;
            lastMouseY = my;
        }

        const auto& currentAtom = history.currentState();
        simView.syncWithAtom(currentAtom);
        simView.update(dt);
        camera.update(dt);

        int fbWidth = 0, fbHeight = 0;
        glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
        glViewport(0, 0, fbWidth, fbHeight);
        glClearColor(0.035f, 0.050f, 0.078f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        renderer.render(simView, camera, fbWidth, fbHeight);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // DockSpace transparente sobre o viewport 3D
        ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);

        hudOverlay.render(currentAtom, camera, simView, 0.0f, 0.0f,
                          static_cast<float>(fbWidth), static_cast<float>(fbHeight));

        controlPanel.render(history, [&]() {
            history.reset(history.baselineState());
        });

        atomic_lab::core::VariationReport report;
        if (history.activeCursor() > 0) {
            report = history.entries()[history.activeCursor() - 1].variation;
        } else {
            report = atomic_lab::core::VariationAnalyzer::summarizeCurrentState(
                currentAtom, history.baselineState().protons(), history.baselineState().neutrons());
        }
        infoPanel.render(currentAtom, report);

        historyPanel.render(history);

        periodicTablePanel.render(currentAtom.atomicNumber(), [&](const atomic_lab::core::ChemicalElement& el) {
            history.reset(atomic_lab::core::AtomState(el));
        });

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    renderer.shutdown();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
