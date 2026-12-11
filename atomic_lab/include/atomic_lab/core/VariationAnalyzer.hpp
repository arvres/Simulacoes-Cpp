#pragma once

#include "atomic_lab/core/AtomState.hpp"
#include <string>
#include <vector>

namespace atomic_lab::core {

struct VariationReport {
    bool elementChanged = false;
    bool becameIsotope = false;
    bool chargeChanged = false;
    IonType resultingIonType = IonType::Neutral;

    std::string headline;                  // Resumo curto da alteração
    std::vector<std::string> explanations; // Mensagens científicas detalhadas
    std::string isotopeAssessment;         // Avaliação do isótopo e estabilidade
};

class VariationAnalyzer {
public:
    static VariationReport analyze(const AtomState& previous,
                                   const AtomState& current,
                                   int baselineProtons,
                                   int baselineNeutrons);

    static VariationReport summarizeCurrentState(const AtomState& current,
                                                 int baselineProtons,
                                                 int baselineNeutrons);
};

} // namespace atomic_lab::core
