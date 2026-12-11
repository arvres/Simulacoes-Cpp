#pragma once

#include <optional>
#include <string>
#include <unordered_map>

namespace atomic_lab::core {

enum class NuclearStability {
    Stable,
    Radioactive,
    UnstableUnknown,
    InvalidNucleus
};

struct IsotopeInfo {
    int protons;
    int neutrons;
    std::string commonName;     // e.g., "Carbono-14", "Deutério"
    NuclearStability stability;
    std::string halfLife;       // e.g., "Estável", "5.730 anos", "4,468 bilhões de anos"
    std::string decayMode;      // e.g., "Nenhum", "Beta- (β-)", "Alfa (α)"
    std::string notes;          // Curiosidade ou uso científico
};

class IsotopeDatabase {
public:
    static const IsotopeDatabase& instance();

    std::optional<IsotopeInfo> lookup(int protons, int neutrons) const;
    NuclearStability evaluateStability(int protons, int neutrons) const;
    std::string stabilityToString(NuclearStability stability) const;

private:
    IsotopeDatabase();
    void initializeIsotopes();

    static long long makeKey(int protons, int neutrons);
    std::unordered_map<long long, IsotopeInfo> isotopes_;
};

} // namespace atomic_lab::core
