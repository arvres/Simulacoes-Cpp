#include "atomic_lab/core/AtomState.hpp"
#include "atomic_lab/core/ElementDatabase.hpp"
#include <algorithm>
#include <sstream>

namespace atomic_lab::core {

namespace {

struct SubshellDef {
    int shellIndex;   // 0=K, 1=L, 2=M, ...
    int principalN;   // 1..7
    char letter;      // s, p, d, f
    int capacity;     // 2, 6, 10, 14
};

const std::vector<SubshellDef>& aufbauOrder() {
    static const std::vector<SubshellDef> order = {
        {0, 1, 's', 2},
        {1, 2, 's', 2}, {1, 2, 'p', 6},
        {2, 3, 's', 2}, {2, 3, 'p', 6},
        {3, 4, 's', 2}, {2, 3, 'd', 10}, {3, 4, 'p', 6},
        {4, 5, 's', 2}, {3, 4, 'd', 10}, {4, 5, 'p', 6},
        {5, 6, 's', 2}, {3, 4, 'f', 14}, {4, 5, 'd', 10}, {5, 6, 'p', 6},
        {6, 7, 's', 2}, {4, 5, 'f', 14}, {5, 6, 'd', 10}, {6, 7, 'p', 6}
    };
    return order;
}

std::string toSuperscript(int value) {
    static const char* digits[] = {"⁰", "¹", "²", "³", "⁴", "⁵", "⁶", "⁷", "⁸", "⁹"};
    std::string s = std::to_string(std::abs(value));
    std::string out;
    if (value < 0) out += "⁻";
    for (char c : s) {
        out += digits[c - '0'];
    }
    return out;
}

} // namespace

AtomState::AtomState()
    : protons_(6), neutrons_(6), electrons_(6) {} // Carbono-12 como padrão inicial

AtomState::AtomState(int protons, int neutrons, int electrons)
    : protons_(std::max(0, protons)),
      neutrons_(std::max(0, neutrons)),
      electrons_(std::max(0, electrons)) {}

AtomState::AtomState(const ChemicalElement& element)
    : protons_(element.atomicNumber),
      neutrons_(element.defaultNeutrons),
      electrons_(element.atomicNumber) {}

IonType AtomState::ionType() const {
    int charge = electricCharge();
    if (charge > 0) return IonType::Cation;
    if (charge < 0) return IonType::Anion;
    return IonType::Neutral;
}

std::string AtomState::ionClassification() const {
    switch (ionType()) {
        case IonType::Neutral: return "Átomo Neutro";
        case IonType::Cation:  return "Cátion (deficiência de elétrons)";
        case IonType::Anion:   return "Ânion (excesso de elétrons)";
    }
    return "Desconhecido";
}

std::string AtomState::formattedCharge() const {
    int q = electricCharge();
    if (q == 0) return "0 (Neutro)";
    if (q > 0) return "+" + std::to_string(q);
    return std::to_string(q);
}

std::string AtomState::isotopeNotation() const {
    std::string sym = elementSymbol();
    std::string out = toSuperscript(massNumber()) + sym;
    int q = electricCharge();
    if (q != 0) {
        if (std::abs(q) > 1) {
            out += toSuperscript(std::abs(q));
        }
        out += (q > 0) ? "⁺" : "⁻";
    }
    return out;
}

bool AtomState::isValidElement() const {
    return protons_ >= 1 && protons_ <= 118;
}

std::optional<ChemicalElement> AtomState::element() const {
    return ElementDatabase::instance().findByAtomicNumber(protons_);
}

std::string AtomState::elementName() const {
    if (auto el = element()) {
        return el->name;
    }
    if (protons_ == 0) {
        return (neutrons_ > 0) ? "Nêutron livre / Núcleo sem prótons" : "Vácuo Quântico";
    }
    return "Elemento Hipotético (Z=" + std::to_string(protons_) + ")";
}

std::string AtomState::elementSymbol() const {
    if (auto el = element()) {
        return el->symbol;
    }
    if (protons_ == 0) return "n⁰";
    return "Z" + std::to_string(protons_);
}

std::vector<int> AtomState::electronShells() const {
    if (electrons_ <= 0) return {};

    // Se for átomo neutro de um elemento conhecido, usa a distribuição exata do banco (inclui exceções como Cr, Cu, etc.)
    if (electricCharge() == 0) {
        if (auto el = element()) {
            return el->shells;
        }
    }

    // Cálculo dinâmico via diagrama de Linus Pauling para íons ou Z > 118
    std::vector<int> shells(7, 0);
    int remaining = electrons_;
    for (const auto& sub : aufbauOrder()) {
        if (remaining <= 0) break;
        int put = std::min(remaining, sub.capacity);
        shells[sub.shellIndex] += put;
        remaining -= put;
    }
    if (remaining > 0) {
        shells.push_back(remaining);
    }
    while (!shells.empty() && shells.back() == 0) {
        shells.pop_back();
    }
    return shells;
}

std::string AtomState::electronConfiguration() const {
    if (electrons_ <= 0) {
        return "Sem elétrons (núcleo nu)";
    }

    if (electricCharge() == 0) {
        if (auto el = element()) {
            return el->electronConfiguration;
        }
    }

    std::ostringstream oss;
    int remaining = electrons_;
    bool first = true;
    for (const auto& sub : aufbauOrder()) {
        if (remaining <= 0) break;
        int put = std::min(remaining, sub.capacity);
        if (!first) oss << " ";
        oss << sub.principalN << sub.letter << toSuperscript(put);
        remaining -= put;
        first = false;
    }
    if (remaining > 0) {
        oss << " +" << remaining << "e⁻";
    }
    return oss.str();
}

std::optional<IsotopeInfo> AtomState::isotopeInfo() const {
    return IsotopeDatabase::instance().lookup(protons_, neutrons_);
}

NuclearStability AtomState::nuclearStability() const {
    return IsotopeDatabase::instance().evaluateStability(protons_, neutrons_);
}

std::string AtomState::nuclearStabilityText() const {
    return IsotopeDatabase::instance().stabilityToString(nuclearStability());
}

bool AtomState::setProtons(int count) {
    if (count < 0 || count > 130) return false;
    protons_ = count;
    return true;
}

bool AtomState::setNeutrons(int count) {
    if (count < 0 || count > 220) return false;
    neutrons_ = count;
    return true;
}

bool AtomState::setElectrons(int count) {
    if (count < 0 || count > 130) return false;
    electrons_ = count;
    return true;
}

bool AtomState::operator==(const AtomState& other) const {
    return protons_ == other.protons_ &&
           neutrons_ == other.neutrons_ &&
           electrons_ == other.electrons_;
}

bool AtomState::operator!=(const AtomState& other) const {
    return !(*this == other);
}

} // namespace atomic_lab::core
