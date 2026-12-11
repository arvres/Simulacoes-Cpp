#include "atomic_lab/core/VariationAnalyzer.hpp"

namespace atomic_lab::core {

VariationReport VariationAnalyzer::analyze(const AtomState& previous,
                                           const AtomState& current,
                                           int baselineProtons,
                                           int baselineNeutrons) {
    VariationReport report;
    report.resultingIonType = current.ionType();

    // 1. Alteração de elemento (prótons mudaram)
    if (previous.protons() != current.protons()) {
        report.elementChanged = true;
        report.explanations.push_back(
            "A alteração no número de prótons resultou em um novo elemento químico: " +
            current.elementName() + " (" + current.elementSymbol() + ", Z=" +
            std::to_string(current.atomicNumber()) + ")."
        );
    }

    // 2. Análise de isótopo (nêutrons diferem do padrão/original mantendo prótons)
    int refNeutrons = (current.protons() == baselineProtons)
                          ? baselineNeutrons
                          : (current.element() ? current.element()->defaultNeutrons : current.neutrons());

    if (previous.protons() == current.protons() && previous.neutrons() != current.neutrons()) {
        if (current.neutrons() != refNeutrons) {
            report.becameIsotope = true;
            report.explanations.push_back(
                "O átomo tornou-se um isótopo do elemento original (" +
                current.elementName() + "-" + std::to_string(current.massNumber()) + ")."
            );
        } else {
            report.explanations.push_back(
                "O número de nêutrons retornou ao isótopo de referência (" +
                current.elementName() + "-" + std::to_string(current.massNumber()) + ")."
            );
        }
    } else if (current.protons() == baselineProtons && current.neutrons() != baselineNeutrons) {
        report.becameIsotope = true;
    }

    // 3. Análise de carga / íon
    if (previous.electricCharge() != current.electricCharge() ||
        previous.electrons() != current.electrons() ||
        previous.protons() != current.protons()) {
        report.chargeChanged = (previous.electricCharge() != current.electricCharge());
        if (current.ionType() == IonType::Anion) {
            report.explanations.push_back(
                "O átomo adquiriu carga negativa (" + current.formattedCharge() + ") e tornou-se um ânion."
            );
        } else if (current.ionType() == IonType::Cation) {
            report.explanations.push_back(
                "O átomo adquiriu carga positiva (" + current.formattedCharge() + ") e tornou-se um cátion."
            );
        } else {
            report.explanations.push_back(
                "O átomo apresenta carga elétrica neutra."
            );
        }
    }

    // 4. Avaliação do isótopo conhecido e estabilidade nuclear
    if (auto iso = current.isotopeInfo()) {
        report.isotopeAssessment = iso->commonName + " — " +
                                   current.nuclearStabilityText() +
                                   " (Meia-vida: " + iso->halfLife +
                                   ", Decaimento: " + iso->decayMode + "). " + iso->notes;
    } else {
        report.isotopeAssessment = current.elementName() + "-" + std::to_string(current.massNumber()) +
                                   " — " + current.nuclearStabilityText() + ".";
    }

    // Headline resumida
    if (report.elementChanged) {
        report.headline = "Transmutação para " + current.elementName() + " (" + current.isotopeNotation() + ")";
    } else if (report.becameIsotope && current.ionType() != IonType::Neutral) {
        report.headline = "Isótopo " + current.elementName() + "-" + std::to_string(current.massNumber()) +
                          " ionizado (" + current.formattedCharge() + ")";
    } else if (report.becameIsotope) {
        report.headline = "Isótopo " + current.elementName() + "-" + std::to_string(current.massNumber());
    } else if (current.ionType() == IonType::Cation) {
        report.headline = "Cátion de " + current.elementName() + " (" + current.formattedCharge() + ")";
    } else if (current.ionType() == IonType::Anion) {
        report.headline = "Ânion de " + current.elementName() + " (" + current.formattedCharge() + ")";
    } else {
        report.headline = "Átomo Neutro de " + current.elementName() + "-" + std::to_string(current.massNumber());
    }

    return report;
}

VariationReport VariationAnalyzer::summarizeCurrentState(const AtomState& current,
                                                         int baselineProtons,
                                                         int baselineNeutrons) {
    return analyze(current, current, baselineProtons, baselineNeutrons);
}

} // namespace atomic_lab::core
