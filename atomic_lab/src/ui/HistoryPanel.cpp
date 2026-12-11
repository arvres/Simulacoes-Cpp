#include "atomic_lab/ui/HistoryPanel.hpp"
#include <imgui.h>

namespace atomic_lab::ui {

void HistoryPanel::render(core::ExperimentHistory& history) {
    ImGui::Begin("Histórico de Experimentos");

    const auto& entries = history.entries();
    const size_t cursor = history.activeCursor();

    ImGui::Text("Estado Inicial Base: %s (p+:%d, n0:%d, e-:%d)",
                history.baselineState().isotopeNotation().c_str(),
                history.baselineState().protons(),
                history.baselineState().neutrons(),
                history.baselineState().electrons());
    ImGui::Separator();

    if (entries.empty()) {
        ImGui::TextDisabled("Nenhuma modificação registrada ainda.");
        ImGui::End();
        return;
    }

    for (size_t i = 0; i < entries.size(); ++i) {
        const auto& entry = entries[i];
        bool isFuture = (i >= cursor);
        if (isFuture) {
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.45f, 0.50f, 0.58f, 1.0f));
        }

        ImGui::Text("#%d %s (%s)", entry.stepIndex,
                    entry.actionDescription.c_str(),
                    entry.delta.describe().c_str());
        ImGui::Text("   Antes: %s  ->  Depois: %s",
                    entry.beforeState.isotopeNotation().c_str(),
                    entry.afterState.isotopeNotation().c_str());
        ImGui::TextWrapped("   Classificação: %s", entry.variation.headline.c_str());
        ImGui::Separator();

        if (isFuture) {
            ImGui::PopStyleColor();
        }
    }

    ImGui::End();
}

} // namespace atomic_lab::ui
