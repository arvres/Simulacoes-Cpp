#include "atomic_lab/ui/ScientificInfoPanel.hpp"
#include <imgui.h>

namespace atomic_lab::ui {

void ScientificInfoPanel::render(const core::AtomState& atom, const core::VariationReport& report) {
    ImGui::Begin("Informações Científicas & Análise");

    ImGui::TextColored(ImVec4(0.18f, 0.88f, 0.98f, 1.0f), "%s (%s) — %s",
                       atom.elementName().c_str(),
                       atom.elementSymbol().c_str(),
                       atom.isotopeNotation().c_str());

    if (auto el = atom.element()) {
        ImGui::Text("Categoria: %s", core::categoryToString(el->category).c_str());
        ImGui::Text("Massa Atômica Padrão: %.4f u", el->atomicMass);
    }

    ImGui::Separator();
    ImGui::Text("Número Atômico (Z = p+): %d", atom.atomicNumber());
    ImGui::Text("Número de Massa (A = p+ + n0): %d", atom.massNumber());
    ImGui::Text("Carga Elétrica (p+ - e-): %s", atom.formattedCharge().c_str());
    ImGui::Text("Classificação Elétrica: %s", atom.ionClassification().c_str());

    ImGui::Separator();
    ImGui::Text("Distribuição Eletrônica:");
    ImGui::TextWrapped("%s", atom.electronConfiguration().c_str());

    auto shells = atom.electronShells();
    if (!shells.empty()) {
        ImGui::Text("Camadas:");
        for (size_t i = 0; i < shells.size(); ++i) {
            ImGui::SameLine();
            ImGui::Text("[%zu:%d]", i + 1, shells[i]);
        }
    }

    ImGui::Separator();
    ImGui::TextColored(ImVec4(0.95f, 0.78f, 0.28f, 1.0f), "Análise Inteligente de Variações:");
    ImGui::TextWrapped("%s", report.headline.c_str());

    for (const auto& msg : report.explanations) {
        ImGui::Bullet();
        ImGui::TextWrapped("%s", msg.c_str());
    }

    ImGui::Spacing();
    ImGui::TextColored(ImVec4(0.55f, 0.90f, 0.65f, 1.0f), "Estabilidade Nuclear & Isótopo:");
    ImGui::TextWrapped("%s", report.isotopeAssessment.c_str());

    ImGui::End();
}

} // namespace atomic_lab::ui
