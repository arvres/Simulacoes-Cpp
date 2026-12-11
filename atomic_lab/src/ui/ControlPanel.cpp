#include "atomic_lab/ui/ControlPanel.hpp"
#include <imgui.h>

namespace atomic_lab::ui {

void ControlPanel::render(core::ExperimentHistory& history,
                          const std::function<void()>& onResetToBaseline) {
    ImGui::Begin("Controle de Partículas");

    core::AtomState current = history.currentState();

    auto particleRow = [&](const char* label, ImVec4 color, int count,
                           const std::function<bool(core::AtomState&)>& decFn,
                           const std::function<bool(core::AtomState&)>& incFn,
                           const char* decAction, const char* incAction) {
        ImGui::PushID(label);
        ImGui::TextColored(color, "%-10s", label);
        ImGui::SameLine(110.0f);
        if (ImGui::Button("-")) {
            core::AtomState next = current;
            if (decFn(next)) {
                history.recordTransition(next, decAction);
            }
        }
        ImGui::SameLine();
        ImGui::Text("%3d", count);
        ImGui::SameLine();
        if (ImGui::Button("+")) {
            core::AtomState next = current;
            if (incFn(next)) {
                history.recordTransition(next, incAction);
            }
        }
        ImGui::PopID();
    };

    particleRow("Prótons", ImVec4(0.95f, 0.32f, 0.35f, 1.0f), current.protons(),
                [](core::AtomState& a) { return a.removeProton(); },
                [](core::AtomState& a) { return a.addProton(); },
                "Remover 1 próton", "Adicionar 1 próton");

    particleRow("Nêutrons", ImVec4(0.32f, 0.62f, 0.98f, 1.0f), current.neutrons(),
                [](core::AtomState& a) { return a.removeNeutron(); },
                [](core::AtomState& a) { return a.addNeutron(); },
                "Remover 1 nêutron", "Adicionar 1 nêutron");

    particleRow("Elétrons", ImVec4(0.15f, 0.92f, 0.96f, 1.0f), current.electrons(),
                [](core::AtomState& a) { return a.removeElectron(); },
                [](core::AtomState& a) { return a.addElectron(); },
                "Remover 1 elétron", "Adicionar 1 elétron");

    ImGui::Separator();

    ImGui::BeginDisabled(!history.canUndo());
    if (ImGui::Button("Desfazer (Undo)")) {
        history.undo();
    }
    ImGui::EndDisabled();

    ImGui::SameLine();
    ImGui::BeginDisabled(!history.canRedo());
    if (ImGui::Button("Refazer (Redo)")) {
        history.redo();
    }
    ImGui::EndDisabled();

    ImGui::SameLine();
    if (ImGui::Button("Reiniciar Experimento")) {
        if (onResetToBaseline) onResetToBaseline();
    }

    ImGui::End();
}

} // namespace atomic_lab::ui
