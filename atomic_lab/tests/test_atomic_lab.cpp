#include "atomic_lab/core/AtomState.hpp"
#include "atomic_lab/core/ElementDatabase.hpp"
#include "atomic_lab/core/ExperimentHistory.hpp"
#include "atomic_lab/core/IsotopeDatabase.hpp"
#include "atomic_lab/core/VariationAnalyzer.hpp"

#include <cassert>
#include <iostream>
#include <string>

using namespace atomic_lab::core;

namespace {

int testsPassed = 0;

void check(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "[FALHA] " << message << "\n";
        std::exit(1);
    }
    ++testsPassed;
}

void testElementDatabaseCompleteness() {
    const auto& db = ElementDatabase::instance();
    check(db.allElements().size() == 118, "Banco de dados deve conter exatamente 118 elementos.");

    for (int z = 1; z <= 118; ++z) {
        auto el = db.findByAtomicNumber(z);
        check(el.has_value(), "Elemento Z=" + std::to_string(z) + " deve existir.");
        check(el->atomicNumber == z, "Número atômico deve corresponder ao índice.");
        check(!el->symbol.empty() && !el->name.empty(), "Símbolo e nome não podem ser vazios.");
    }

    auto carbon = db.findBySymbol("c");
    check(carbon.has_value() && carbon->atomicNumber == 6 && carbon->name == "Carbono",
          "Busca case-insensitive por símbolo 'c' deve retornar Carbono.");

    auto oganesson = db.findByAtomicNumber(118);
    check(oganesson.has_value() && oganesson->symbol == "Og", "Z=118 deve ser Oganessônio (Og).");

    auto searchResults = db.search("Urânio");
    check(!searchResults.empty() && searchResults[0].atomicNumber == 92,
          "Busca textual por 'Urânio' deve encontrar Z=92.");
}

void testAtomFormulasAndShells() {
    AtomState carbon(6, 6, 6);
    check(carbon.atomicNumber() == 6, "Z do Carbono-12 deve ser 6.");
    check(carbon.massNumber() == 12, "A do Carbono-12 deve ser 12.");
    check(carbon.electricCharge() == 0, "Carga do Carbono neutro deve ser 0.");
    check(carbon.ionType() == IonType::Neutral, "Carbono com 6p e 6e deve ser neutro.");
    check(carbon.electronShells() == std::vector<int>({2, 4}), "Camadas do Carbono devem ser {2, 4}.");

    // Ânion Cloro (Cl-)
    AtomState chloride(17, 18, 18);
    check(chloride.atomicNumber() == 17, "Z do Cloreto deve ser 17.");
    check(chloride.massNumber() == 35, "A do Cloreto-35 deve ser 35.");
    check(chloride.electricCharge() == -1, "Carga do Cloreto deve ser -1.");
    check(chloride.ionType() == IonType::Anion, "Excesso de elétrons deve classificar como Ânion.");
    check(chloride.electronShells() == std::vector<int>({2, 8, 8}), "Cl- deve ter octeto completo {2, 8, 8}.");

    // Cátion Sódio (Na+)
    AtomState sodiumIon(11, 12, 10);
    check(sodiumIon.electricCharge() == +1, "Carga do Na+ deve ser +1.");
    check(sodiumIon.ionType() == IonType::Cation, "Deficiência de elétrons deve classificar como Cátion.");
    check(sodiumIon.electronShells() == std::vector<int>({2, 8}), "Na+ deve ter camadas {2, 8}.");
}

void testVariationAnalyzerAndIsotopes() {
    AtomState baseline(6, 6, 6); // Carbono-12

    // 1. Mudança de nêutrons -> Isótopo Carbono-14 (Radioativo)
    AtomState c14(6, 8, 6);
    auto repIsotope = VariationAnalyzer::analyze(baseline, c14, baseline.protons(), baseline.neutrons());
    check(repIsotope.becameIsotope, "C-12 -> C-14 deve ser detectado como isótopo.");
    check(!repIsotope.elementChanged, "Mesmo Z não deve alterar o elemento.");
    check(c14.nuclearStability() == NuclearStability::Radioactive, "Carbono-14 deve ser identificado como radioativo.");

    // 2. Mudança de elétrons -> Ânion
    AtomState cAnion(6, 6, 7);
    auto repAnion = VariationAnalyzer::analyze(baseline, cAnion, baseline.protons(), baseline.neutrons());
    check(repAnion.resultingIonType == IonType::Anion, "Ganho de elétron deve gerar ânion.");

    // 3. Mudança de prótons -> Novo elemento (Nitrogênio)
    AtomState nitrogen(7, 6, 6);
    auto repTransmute = VariationAnalyzer::analyze(baseline, nitrogen, baseline.protons(), baseline.neutrons());
    check(repTransmute.elementChanged, "Alteração de prótons deve sinalizar novo elemento.");
    check(nitrogen.elementSymbol() == "N", "Z=7 deve ser Nitrogênio (N).");
    check(repTransmute.resultingIonType == IonType::Cation, "7p e 6e deve indicar cátion (+1).");
}

void testExperimentHistoryUndoRedo() {
    AtomState initial(6, 6, 6);
    ExperimentHistory history(initial);

    check(!history.canUndo() && !history.canRedo(), "Histórico inicial não deve permitir Undo/Redo.");

    AtomState step1 = initial;
    step1.addNeutron();
    history.recordTransition(step1, "Adicionar 1 nêutron");

    AtomState step2 = step1;
    step2.addElectron();
    history.recordTransition(step2, "Adicionar 1 elétron");

    check(history.entries().size() == 2, "Histórico deve registrar 2 transições.");
    check(history.canUndo(), "Deve permitir Undo.");

    AtomState afterUndo = history.undo();
    check(afterUndo == step1, "Undo deve restaurar estado intermediário.");
    check(history.canRedo(), "Após Undo, deve permitir Redo.");

    AtomState afterRedo = history.redo();
    check(afterRedo == step2, "Redo deve restaurar estado avançado.");

    history.reset(AtomState(1, 0, 1));
    check(history.entries().empty() && history.currentState().protons() == 1,
          "Reset deve limpar histórico e carregar novo átomo base.");
}

} // namespace

int main() {
    testElementDatabaseCompleteness();
    testAtomFormulasAndShells();
    testVariationAnalyzerAndIsotopes();
    testExperimentHistoryUndoRedo();

    std::cout << "Atomic Lab Core Tests: " << testsPassed << " verificações aprovadas com sucesso!\n";
    return 0;
}
