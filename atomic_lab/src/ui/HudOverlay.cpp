#include "atomic_lab/ui/HudOverlay.hpp"
#include <imgui.h>

namespace atomic_lab::ui {

void HudOverlay::render(const core::AtomState& atom,
                        render::Camera3D& camera,
                        render::AtomSimulationView& simView,
                        float viewportX,
                        float viewportY,
                        float viewportW,
                        float viewportH) {
    ImGuiWindowFlags hudFlags = ImGuiWindowFlags_NoDecoration |
                                ImGuiWindowFlags_AlwaysAutoResize |
                                ImGuiWindowFlags_NoSavedSettings |
                                ImGuiWindowFlags_NoFocusOnAppearing |
                                ImGuiWindowFlags_NoNav;

    // 1. HUD superior esquerdo com identidade do átomo
    ImGui::SetNextWindowPos(ImVec2(viewportX + 14.0f, viewportY + 14.0f), ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(0.72f);
    if (ImGui::Begin("##AtomHudTopLeft", nullptr, hudFlags)) {
        ImGui::TextColored(ImVec4(0.18f, 0.88f, 0.98f, 1.0f), "%s (%s)",
                           atom.elementName().c_str(), atom.elementSymbol().c_str());
        ImGui::SameLine();
        ImGui::TextDisabled("| %s", atom.isotopeNotation().c_str());

        ImGui::Text("Z = %d   |   A = %d   |   Carga: %s",
                    atom.atomicNumber(), atom.massNumber(), atom.formattedCharge().c_str());
        ImGui::TextColored(ImVec4(0.95f, 0.35f, 0.38f, 1.0f), "p+: %d", atom.protons());
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.35f, 0.65f, 0.98f, 1.0f), "n0: %d", atom.neutrons());
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.15f, 0.92f, 0.96f, 1.0f), "e-: %d", atom.electrons());
    }
    ImGui::End();

    // 2. Barra inferior de controles de visualização e aviso de modelo simplificado
    ImGui::SetNextWindowPos(ImVec2(viewportX + 14.0f, viewportY + viewportH - 68.0f), ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(0.75f);
    if (ImGui::Begin("##AtomHudBottom", nullptr, hudFlags)) {
        if (ImGui::Button(simView.isPaused() ? "Retomar" : "Pausar")) {
            simView.setPaused(!simView.isPaused());
        }
        ImGui::SameLine();
        float speed = simView.speedMultiplier();
        ImGui::SetNextItemWidth(90.0f);
        if (ImGui::SliderFloat("Vel.", &speed, 0.2f, 3.0f, "%.1fx")) {
            simView.setSpeedMultiplier(speed);
        }
        ImGui::SameLine();
        if (ImGui::Button("Núcleo")) camera.setScalePreset(render::ViewScalePreset::NucleusFocus);
        ImGui::SameLine();
        if (ImGui::Button("Átomo")) camera.setScalePreset(render::ViewScalePreset::StandardAtom);
        ImGui::SameLine();
        if (ImGui::Button("Órbitas")) camera.setScalePreset(render::ViewScalePreset::WideOrbital);
        ImGui::SameLine();
        if (ImGui::Button("Reset Câmera")) camera.reset();

        ImGui::TextDisabled(
            "Modelo visual simplificado (órbitas ilustrativas): não representa posições quânticas literais dos elétrons."
        );
    }
    ImGui::End();
    (void)viewportW;
}

} // namespace atomic_lab::ui
