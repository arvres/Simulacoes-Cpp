#include "atomic_lab/core/IsotopeDatabase.hpp"
#include <cmath>

namespace atomic_lab::core {

const IsotopeDatabase& IsotopeDatabase::instance() {
    static IsotopeDatabase db;
    return db;
}

IsotopeDatabase::IsotopeDatabase() {
    initializeIsotopes();
}

long long IsotopeDatabase::makeKey(int protons, int neutrons) {
    return (static_cast<long long>(protons) << 32) | static_cast<unsigned int>(neutrons);
}

void IsotopeDatabase::initializeIsotopes() {
    auto add = [&](int p, int n, const std::string& name, NuclearStability stab,
                   const std::string& halfLife, const std::string& decay, const std::string& notes) {
        isotopes_[makeKey(p, n)] = IsotopeInfo{p, n, name, stab, halfLife, decay, notes};
    };

    // Hidrogênio (Z=1)
    add(1, 0, "Prótio (Hidrogênio-1)", NuclearStability::Stable, "Estável", "Nenhum", "Isótopo mais abundante do universo (~99,98%).");
    add(1, 1, "Deutério (Hidrogênio-2)", NuclearStability::Stable, "Estável", "Nenhum", "Usado em água pesada e reatores de fusão.");
    add(1, 2, "Trítio (Hidrogênio-3)", NuclearStability::Radioactive, "12,32 anos", "Beta- (β-)", "Decai para Hélio-3; usado em fusão nuclear.");

    // Hélio (Z=2)
    add(2, 1, "Hélio-3", NuclearStability::Stable, "Estável", "Nenhum", "Raro na Terra, promissor para fusão aneutrônica.");
    add(2, 2, "Hélio-4", NuclearStability::Stable, "Estável", "Nenhum", "Núcleo duplamente mágico (partícula alfa).");
    add(2, 4, "Hélio-6", NuclearStability::Radioactive, "806,7 ms", "Beta- (β-)", "Núcleo halo rico em nêutrons.");

    // Lítio (Z=3)
    add(3, 3, "Lítio-6", NuclearStability::Stable, "Estável", "Nenhum", "Usado na produção de trítio.");
    add(3, 4, "Lítio-7", NuclearStability::Stable, "Estável", "Nenhum", "Isótopo mais comum do lítio (~92,4%).");

    // Berílio (Z=4)
    add(4, 5, "Berílio-9", NuclearStability::Stable, "Estável", "Nenhum", "Único isótopo estável do berílio.");
    add(4, 6, "Berílio-10", NuclearStability::Radioactive, "1,39 milhão de anos", "Beta- (β-)", "Usado em geocronologia e estudos solares.");

    // Boro (Z=5)
    add(5, 5, "Boro-10", NuclearStability::Stable, "Estável", "Nenhum", "Alta seção de choque para absorção de nêutrons.");
    add(5, 6, "Boro-11", NuclearStability::Stable, "Estável", "Nenhum", "Representa ~80% do boro natural.");

    // Carbono (Z=6)
    add(6, 5, "Carbono-11", NuclearStability::Radioactive, "20,36 min", "Beta+ (β+)", "Usado como radiotraçador em tomografia PET.");
    add(6, 6, "Carbono-12", NuclearStability::Stable, "Estável", "Nenhum", "Padrão internacional de massa atômica (12 u).");
    add(6, 7, "Carbono-13", NuclearStability::Stable, "Estável", "Nenhum", "Essencial em espectroscopia de RMN.");
    add(6, 8, "Carbono-14", NuclearStability::Radioactive, "5.730 anos", "Beta- (β-)", "Utilizado na datação arqueológica por radiocarbono.");

    // Nitrogênio (Z=7)
    add(7, 6, "Nitrogênio-13", NuclearStability::Radioactive, "9,96 min", "Beta+ (β+)", "Traçador PET para perfusão miocárdica.");
    add(7, 7, "Nitrogênio-14", NuclearStability::Stable, "Estável", "Nenhum", "Compõe ~99,6% do nitrogênio atmosférico.");
    add(7, 8, "Nitrogênio-15", NuclearStability::Stable, "Estável", "Nenhum", "Usado em estudos de ciclo do nitrogênio.");

    // Oxigênio (Z=8)
    add(8, 8, "Oxigênio-16", NuclearStability::Stable, "Estável", "Nenhum", "Núcleo duplamente mágico; ~99,76% do oxigênio.");
    add(8, 9, "Oxigênio-17", NuclearStability::Stable, "Estável", "Nenhum", "Possui spin nuclear, útil em RMN.");
    add(8, 10, "Oxigênio-18", NuclearStability::Stable, "Estável", "Nenhum", "Usado em paleoclimatologia (razão δ¹⁸O).");

    // Flúor, Neônio, Sódio, Magnésio, Alumínio, Silício, Fósforo, Enxofre, Cloro
    add(9, 10, "Flúor-19", NuclearStability::Stable, "Estável", "Nenhum", "Único isótopo estável do flúor.");
    add(10, 10, "Neônio-20", NuclearStability::Stable, "Estável", "Nenhum", "Principal isótopo do neônio.");
    add(11, 11, "Sódio-22", NuclearStability::Radioactive, "2,60 anos", "Beta+ (β+)", "Fonte padrão de pósitrons.");
    add(11, 12, "Sódio-23", NuclearStability::Stable, "Estável", "Nenhum", "Único isótopo estável do sódio.");
    add(11, 13, "Sódio-24", NuclearStability::Radioactive, "14,96 h", "Beta- (β-)", "Usado em testes de vazamento industrial.");
    add(12, 12, "Magnésio-24", NuclearStability::Stable, "Estável", "Nenhum", "Abundância natural de ~79%.");
    add(13, 14, "Alumínio-27", NuclearStability::Stable, "Estável", "Nenhum", "Único isótopo estável do alumínio.");
    add(14, 14, "Silício-28", NuclearStability::Stable, "Estável", "Nenhum", "Base da crosta terrestre e semicondutores.");
    add(15, 16, "Fósforo-31", NuclearStability::Stable, "Estável", "Nenhum", "Único isótopo estável do fósforo.");
    add(15, 17, "Fósforo-32", NuclearStability::Radioactive, "14,27 dias", "Beta- (β-)", "Marcador em biologia molecular.");
    add(16, 16, "Enxofre-32", NuclearStability::Stable, "Estável", "Nenhum", "Abundância natural de ~95%.");
    add(17, 18, "Cloro-35", NuclearStability::Stable, "Estável", "Nenhum", "Abundância natural de ~75,8%.");
    add(17, 20, "Cloro-37", NuclearStability::Stable, "Estável", "Nenhum", "Abundância natural de ~24,2%.");

    // Argônio, Potássio, Cálcio, Ferro, Cobalto, Cobre, Ouro, Chumbo, Urânio, Plutônio
    add(18, 22, "Argônio-40", NuclearStability::Stable, "Estável", "Nenhum", "Oriundo do decaimento do Potássio-40 na crosta.");
    add(19, 20, "Potássio-39", NuclearStability::Stable, "Estável", "Nenhum", "Abundância natural de ~93,3%.");
    add(19, 21, "Potássio-40", NuclearStability::Radioactive, "1,248 bilhão de anos", "Beta- / Captura e⁻", "Usado na datação Potássio-Argônio de rochas.");
    add(20, 20, "Cálcio-40", NuclearStability::Stable, "Estável", "Nenhum", "Núcleo duplamente mágico (Z=20, N=20).");
    add(26, 30, "Ferro-56", NuclearStability::Stable, "Estável", "Nenhum", "Um dos núcleos com maior energia de ligação por núcleon.");
    add(27, 32, "Cobalto-59", NuclearStability::Stable, "Estável", "Nenhum", "Único isótopo estável do cobalto.");
    add(27, 33, "Cobalto-60", NuclearStability::Radioactive, "5,27 anos", "Beta- (β-) + Gama", "Usado em radioterapia e esterilização.");
    add(29, 34, "Cobre-63", NuclearStability::Stable, "Estável", "Nenhum", "Abundância natural de ~69,2%.");
    add(29, 36, "Cobre-65", NuclearStability::Stable, "Estável", "Nenhum", "Abundância natural de ~30,8%.");
    add(47, 60, "Prata-107", NuclearStability::Stable, "Estável", "Nenhum", "Abundância natural de ~51,8%.");
    add(53, 74, "Iodo-127", NuclearStability::Stable, "Estável", "Nenhum", "Único isótopo estável do iodo.");
    add(53, 78, "Iodo-131", NuclearStability::Radioactive, "8,02 dias", "Beta- (β-)", "Usado no tratamento de doenças da tireoide.");
    add(79, 118, "Ouro-197", NuclearStability::Stable, "Estável", "Nenhum", "Único isótopo estável do ouro.");
    add(82, 126, "Chumbo-208", NuclearStability::Stable, "Estável", "Nenhum", "Núcleo duplamente mágico mais pesado conhecido (Z=82, N=126).");
    add(88, 138, "Rádio-226", NuclearStability::Radioactive, "1.600 anos", "Alfa (α)", "Descoberto por Marie e Pierre Curie em 1898.");
    add(92, 143, "Urânio-235", NuclearStability::Radioactive, "703,8 milhões de anos", "Alfa (α)", "Isótopo físsil usado em reatores nucleares.");
    add(92, 146, "Urânio-238", NuclearStability::Radioactive, "4,468 bilhões de anos", "Alfa (α)", "Isótopo mais abundante do urânio (~99,3%).");
    add(94, 145, "Plutônio-239", NuclearStability::Radioactive, "24.110 anos", "Alfa (α)", "Isótopo físsil produzido em reatores.");
}

std::optional<IsotopeInfo> IsotopeDatabase::lookup(int protons, int neutrons) const {
    auto it = isotopes_.find(makeKey(protons, neutrons));
    if (it != isotopes_.end()) {
        return it->second;
    }
    return std::nullopt;
}

NuclearStability IsotopeDatabase::evaluateStability(int protons, int neutrons) const {
    if (protons <= 0 || neutrons < 0) {
        return NuclearStability::InvalidNucleus;
    }
    if (protons == 1 && neutrons == 0) {
        return NuclearStability::Stable;
    }
    if (protons > 1 && neutrons == 0) {
        return NuclearStability::InvalidNucleus; // Dipróton / núcleos sem nêutrons são ligados apenas para Z=1
    }

    if (auto known = lookup(protons, neutrons)) {
        return known->stability;
    }

    // Todos os elementos com Z > 82 (exceto casos muito específicos como Bi-209 de meia-vida extrema) são radioativos
    if (protons > 82 || protons == 43 || protons == 61) {
        return NuclearStability::Radioactive;
    }

    // Heurística do cinturão de estabilidade nuclear (razão N/Z)
    double z = static_cast<double>(protons);
    double idealRatio = 1.0 + 0.015 * std::pow(z, 0.6666667);
    double actualRatio = static_cast<double>(neutrons) / z;
    double deviation = std::abs(actualRatio - idealRatio);

    if (protons <= 20) {
        // Elementos leves preferem N ≈ Z
        if (std::abs(neutrons - protons) <= 1 || (protons >= 17 && std::abs(neutrons - protons) <= 3)) {
            return NuclearStability::UnstableUnknown;
        }
        return NuclearStability::Radioactive;
    }

    if (deviation <= 0.14) {
        return NuclearStability::UnstableUnknown;
    }
    return NuclearStability::Radioactive;
}

std::string IsotopeDatabase::stabilityToString(NuclearStability stability) const {
    switch (stability) {
        case NuclearStability::Stable:          return "Estável";
        case NuclearStability::Radioactive:     return "Radioativo / Instável";
        case NuclearStability::UnstableUnknown: return "Possivelmente estável / Dados não catalogados";
        case NuclearStability::InvalidNucleus:  return "Núcleo inviável (sem ligação nuclear)";
    }
    return "Desconhecido";
}

} // namespace atomic_lab::core
