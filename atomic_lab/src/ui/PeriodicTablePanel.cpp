#include "atomic_lab/ui/PeriodicTablePanel.hpp"
#include "atomic_lab/core/ElementDatabase.hpp"
#include <imgui.h>
#include <array>

namespace atomic_lab::ui {

void PeriodicTablePanel::render(int selectedAtomicNumber, const ElementSelectedCallback& onSelect) {
    ImGui::Begin("Tabela Periódica Interativa (118 Elementos)");

    const auto& db = core::ElementDatabase::instance();

    ImGui::SetNextItemWidth(240.0f);
    ImGui::InputTextWithHint("##SearchElem", "Pesquisar por nome, símbolo ou Z...",
                             searchBuffer_, sizeof(searchBuffer_));
    ImGui::SameLine();
    if (ImGui::Button("Limpar")) {
        searchBuffer_[0] = '\0';
        highlightedCategory_.reset();
    }

    // Filtro rápido por família química
    ImGui::SameLine();
    ImGui::TextDisabled("Família:");
    const std::array<core::ElementCategory, 9> categories = {
        core::ElementCategory::AlkaliMetal,
        core::ElementCategory::AlkalineEarthMetal,
        core::ElementCategory::TransitionMetal,
        core::ElementCategory::PostTransitionMetal,
        core::ElementCategory::Metalloid,
        core::ElementCategory::ReactiveNonmetal,
        core::ElementCategory::NobleGas,
        core::ElementCategory::Lanthanide,
        core::ElementCategory::Actinide
    };

    for (auto cat : categories) {
        ImGui::SameLine();
        auto col = core::categoryToColor(cat);
        bool active = highlightedCategory_.has_value() && *highlightedCategory_ == cat;
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(col[0] * (active ? 0.85f : 0.35f),
                                                      col[1] * (active ? 0.85f : 0.35f),
                                                      col[2] * (active ? 0.85f : 0.35f), 1.0f));
        std::string label = core::categoryToString(cat);
        if (ImGui::SmallButton(label.c_str())) {
            if (active) highlightedCategory_.reset();
            else highlightedCategory_ = cat;
        }
        ImGui::PopStyleColor();
    }

    ImGui::Separator();

    std::string query(searchBuffer_);
    auto matches = db.search(query);
    auto isMatched = [&](int z) {
        for (const auto& m : matches) {
            if (m.atomicNumber == z) return true;
        }
        return false;
    };

    // Grade principal 18 colunas x 7 períodos + 2 linhas f-block
    const ImVec2 tileSize(44.0f, 44.0f);
    auto drawElementTile = [&](const core::ChemicalElement& el) {
        bool selected = (el.atomicNumber == selectedAtomicNumber);
        bool searchMatch = query.empty() || isMatched(el.atomicNumber);
        bool familyMatch = !highlightedCategory_.has_value() || (*highlightedCategory_ == el.category);
        bool dimmed = (!searchMatch || !familyMatch) && !selected;

        auto col = core::categoryToColor(el.category);
        float factor = dimmed ? 0.18f : (selected ? 0.95f : 0.48f);

        ImGui::PushID(el.atomicNumber);
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(col[0] * factor, col[1] * factor, col[2] * factor, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(col[0] * 0.85f, col[1] * 0.85f, col[2] * 0.85f, 1.0f));
        if (selected) {
            ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        }

        std::string btnLabel = std::to_string(el.atomicNumber) + "\n" + el.symbol;
        if (ImGui::Button(btnLabel.c_str(), tileSize)) {
            if (onSelect) onSelect(el);
        }

        if (selected) ImGui::PopStyleColor();
        ImGui::PopStyleColor(2);

        if (ImGui::IsItemHovered()) {
            ImGui::BeginTooltip();
            ImGui::Text("%d — %s (%s)", el.atomicNumber, el.name.c_str(), el.symbol.c_str());
            ImGui::Text("Massa Atômica: %.4f u", el.atomicMass);
            ImGui::Text("Categoria: %s", core::categoryToString(el.category).c_str());
            ImGui::Text("Distribuição: %s", el.electronConfiguration.c_str());
            ImGui::EndTooltip();
        }
        ImGui::PopID();
    };

    // Mapeia períodos 1..7 e grupos 1..18
    for (int period = 1; period <= 7; ++period) {
        for (int group = 1; group <= 18; ++group) {
            if (group > 1) ImGui::SameLine();

            const core::ChemicalElement* cellElem = nullptr;
            for (const auto& el : db.allElements()) {
                if (el.period == period && el.group == group) {
                    cellElem = &el;
                    break;
                }
            }

            if (cellElem) {
                drawElementTile(*cellElem);
            } else {
                ImGui::Dummy(tileSize);
            }
        }
    }

    ImGui::Spacing();
    // Lantanídeos (58..71) e Actinídeos (90..103)
    auto drawFBlockRow = [&](const char* label, int zStart, int zEnd) {
        ImGui::TextDisabled("%s", label);
        ImGui::SameLine(132.0f);
        for (int z = zStart; z <= zEnd; ++z) {
            if (z > zStart) ImGui::SameLine();
            if (auto el = db.findByAtomicNumber(z)) {
                drawElementTile(*el);
            }
        }
    };

    drawFBlockRow("Lantanídeos:", 58, 71);
    drawFBlockRow("Actinídeos: ", 90, 103);

    ImGui::End();
}

} // namespace atomic_lab::ui
