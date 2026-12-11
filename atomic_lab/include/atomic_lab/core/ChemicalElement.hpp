#pragma once

#include <array>
#include <string>
#include <vector>

namespace atomic_lab::core {

enum class ElementCategory {
    AlkaliMetal,
    AlkalineEarthMetal,
    TransitionMetal,
    PostTransitionMetal,
    Metalloid,
    ReactiveNonmetal,
    NobleGas,
    Lanthanide,
    Actinide,
    Unknown
};

struct ChemicalElement {
    int atomicNumber;                  // Z (1..118)
    std::string symbol;                // e.g., "C"
    std::string name;                  // e.g., "Carbono"
    double atomicMass;                 // u (Daltons)
    int defaultNeutrons;               // Most abundant / standard isotope N
    int period;                        // 1..7
    int group;                         // 1..18 (0 for f-block layout or mapped)
    ElementCategory category;
    std::string electronConfiguration; // e.g., "1s² 2s² 2p²"
    std::vector<int> shells;           // Electrons per shell (K, L, M, N, O, P, Q)
};

std::string categoryToString(ElementCategory category);
std::array<float, 4> categoryToColor(ElementCategory category);

} // namespace atomic_lab::core
