#pragma once

#include "atomic_lab/core/ChemicalElement.hpp"
#include "atomic_lab/core/IsotopeDatabase.hpp"
#include <optional>
#include <string>
#include <vector>

namespace atomic_lab::core {

enum class IonType {
    Neutral,
    Cation,
    Anion
};

class AtomState {
public:
    AtomState();
    AtomState(int protons, int neutrons, int electrons);
    explicit AtomState(const ChemicalElement& element);

    // Getters
    int protons() const { return protons_; }
    int neutrons() const { return neutrons_; }
    int electrons() const { return electrons_; }

    // Fórmulas fundamentais
    int atomicNumber() const { return protons_; }               // Z = prótons
    int massNumber() const { return protons_ + neutrons_; }     // A = prótons + nêutrons
    int electricCharge() const { return protons_ - electrons_; } // q = prótons - elétrons

    IonType ionType() const;
    std::string ionClassification() const;
    std::string formattedCharge() const;
    std::string isotopeNotation() const; // e.g. "¹²C" ou "¹⁴C²⁻"

    // Identificação química
    bool isValidElement() const;
    std::optional<ChemicalElement> element() const;
    std::string elementName() const;
    std::string elementSymbol() const;

    // Distribuição eletrônica dinâmica (camadas e subníveis)
    std::vector<int> electronShells() const;
    std::string electronConfiguration() const;

    // Estabilidade e isótopos
    std::optional<IsotopeInfo> isotopeInfo() const;
    NuclearStability nuclearStability() const;
    std::string nuclearStabilityText() const;

    // Mutadores seguros (impedem contagens negativas)
    bool setProtons(int count);
    bool setNeutrons(int count);
    bool setElectrons(int count);

    bool addProton() { return setProtons(protons_ + 1); }
    bool removeProton() { return setProtons(protons_ - 1); }
    bool addNeutron() { return setNeutrons(neutrons_ + 1); }
    bool removeNeutron() { return setNeutrons(neutrons_ - 1); }
    bool addElectron() { return setElectrons(electrons_ + 1); }
    bool removeElectron() { return setElectrons(electrons_ - 1); }

    bool operator==(const AtomState& other) const;
    bool operator!=(const AtomState& other) const;

private:
    int protons_;
    int neutrons_;
    int electrons_;
};

} // namespace atomic_lab::core
