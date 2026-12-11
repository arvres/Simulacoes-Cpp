#include "atomic_lab/core/ElementDatabase.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>

namespace atomic_lab::core {

namespace {

std::string toLowerAscii(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return s;
}

} // namespace

const ElementDatabase& ElementDatabase::instance() {
    static ElementDatabase db;
    return db;
}

ElementDatabase::ElementDatabase() {
    initializeElements();
}

const std::vector<ChemicalElement>& ElementDatabase::allElements() const {
    return elements_;
}

std::optional<ChemicalElement> ElementDatabase::findByAtomicNumber(int z) const {
    if (z < 1 || z > static_cast<int>(elements_.size())) {
        return std::nullopt;
    }
    return elements_[static_cast<size_t>(z - 1)];
}

std::optional<ChemicalElement> ElementDatabase::findBySymbol(const std::string& symbol) const {
    std::string target = toLowerAscii(symbol);
    for (const auto& el : elements_) {
        if (toLowerAscii(el.symbol) == target) {
            return el;
        }
    }
    return std::nullopt;
}

std::vector<ChemicalElement> ElementDatabase::search(const std::string& query) const {
    if (query.empty()) {
        return elements_;
    }
    std::string q = toLowerAscii(query);
    std::vector<ChemicalElement> results;
    for (const auto& el : elements_) {
        if (toLowerAscii(el.symbol).find(q) != std::string::npos ||
            toLowerAscii(el.name).find(q) != std::string::npos ||
            std::to_string(el.atomicNumber) == q) {
            results.push_back(el);
        }
    }
    return results;
}

std::vector<ChemicalElement> ElementDatabase::filterByCategory(ElementCategory category) const {
    std::vector<ChemicalElement> results;
    for (const auto& el : elements_) {
        if (el.category == category) {
            results.push_back(el);
        }
    }
    return results;
}

void ElementDatabase::initializeElements() {
    elements_.reserve(118);

    using Cat = ElementCategory;
    auto add = [&](int z, const char* sym, const char* name, double mass, int defN,
                   int period, int group, Cat cat, const char* cfg, std::vector<int> shells) {
        elements_.push_back(ChemicalElement{z, sym, name, mass, defN, period, group, cat, cfg, std::move(shells)});
    };

    // Período 1
    add(1,   "H",  "Hidrogênio",  1.008,   0,  1, 1,  Cat::ReactiveNonmetal, "1s¹", {1});
    add(2,   "He", "Hélio",       4.0026,  2,  1, 18, Cat::NobleGas,         "1s²", {2});

    // Período 2
    add(3,   "Li", "Lítio",       6.94,    4,  2, 1,  Cat::AlkaliMetal,        "[He] 2s¹", {2, 1});
    add(4,   "Be", "Berílio",     9.0122,  5,  2, 2,  Cat::AlkalineEarthMetal, "[He] 2s²", {2, 2});
    add(5,   "B",  "Boro",        10.81,   6,  2, 13, Cat::Metalloid,          "[He] 2s² 2p¹", {2, 3});
    add(6,   "C",  "Carbono",     12.011,  6,  2, 14, Cat::ReactiveNonmetal,   "[He] 2s² 2p²", {2, 4});
    add(7,   "N",  "Nitrogênio",  14.007,  7,  2, 15, Cat::ReactiveNonmetal,   "[He] 2s² 2p³", {2, 5});
    add(8,   "O",  "Oxigênio",    15.999,  8,  2, 16, Cat::ReactiveNonmetal,   "[He] 2s² 2p⁴", {2, 6});
    add(9,   "F",  "Flúor",       18.998,  10, 2, 17, Cat::ReactiveNonmetal,   "[He] 2s² 2p⁵", {2, 7});
    add(10,  "Ne", "Neônio",      20.180,  10, 2, 18, Cat::NobleGas,           "[He] 2s² 2p⁶", {2, 8});

    // Período 3
    add(11,  "Na", "Sódio",       22.990,  12, 3, 1,  Cat::AlkaliMetal,         "[Ne] 3s¹", {2, 8, 1});
    add(12,  "Mg", "Magnésio",    24.305,  12, 3, 2,  Cat::AlkalineEarthMetal,  "[Ne] 3s²", {2, 8, 2});
    add(13,  "Al", "Alumínio",    26.982,  14, 3, 13, Cat::PostTransitionMetal, "[Ne] 3s² 3p¹", {2, 8, 3});
    add(14,  "Si", "Silício",     28.085,  14, 3, 14, Cat::Metalloid,           "[Ne] 3s² 3p²", {2, 8, 4});
    add(15,  "P",  "Fósforo",     30.974,  16, 3, 15, Cat::ReactiveNonmetal,    "[Ne] 3s² 3p³", {2, 8, 5});
    add(16,  "S",  "Enxofre",     32.06,   16, 3, 16, Cat::ReactiveNonmetal,    "[Ne] 3s² 3p⁴", {2, 8, 6});
    add(17,  "Cl", "Cloro",       35.45,   18, 3, 17, Cat::ReactiveNonmetal,    "[Ne] 3s² 3p⁵", {2, 8, 7});
    add(18,  "Ar", "Argônio",     39.948,  22, 3, 18, Cat::NobleGas,            "[Ne] 3s² 3p⁶", {2, 8, 8});

    // Período 4
    add(19,  "K",  "Potássio",    39.098,  20, 4, 1,  Cat::AlkaliMetal,         "[Ar] 4s¹", {2, 8, 8, 1});
    add(20,  "Ca", "Cálcio",      40.078,  20, 4, 2,  Cat::AlkalineEarthMetal,  "[Ar] 4s²", {2, 8, 8, 2});
    add(21,  "Sc", "Escândio",    44.956,  24, 4, 3,  Cat::TransitionMetal,     "[Ar] 3d¹ 4s²", {2, 8, 9, 2});
    add(22,  "Ti", "Titânio",     47.867,  26, 4, 4,  Cat::TransitionMetal,     "[Ar] 3d² 4s²", {2, 8, 10, 2});
    add(23,  "V",  "Vanádio",     50.942,  28, 4, 5,  Cat::TransitionMetal,     "[Ar] 3d³ 4s²", {2, 8, 11, 2});
    add(24,  "Cr", "Cromo",       51.996,  28, 4, 6,  Cat::TransitionMetal,     "[Ar] 3d⁵ 4s¹", {2, 8, 13, 1});
    add(25,  "Mn", "Manganês",    54.938,  30, 4, 7,  Cat::TransitionMetal,     "[Ar] 3d⁵ 4s²", {2, 8, 13, 2});
    add(26,  "Fe", "Ferro",       55.845,  30, 4, 8,  Cat::TransitionMetal,     "[Ar] 3d⁶ 4s²", {2, 8, 14, 2});
    add(27,  "Co", "Cobalto",     58.933,  32, 4, 9,  Cat::TransitionMetal,     "[Ar] 3d⁷ 4s²", {2, 8, 15, 2});
    add(28,  "Ni", "Níquel",      58.693,  31, 4, 10, Cat::TransitionMetal,     "[Ar] 3d⁸ 4s²", {2, 8, 16, 2});
    add(29,  "Cu", "Cobre",       63.546,  35, 4, 11, Cat::TransitionMetal,     "[Ar] 3d¹⁰ 4s¹", {2, 8, 18, 1});
    add(30,  "Zn", "Zinco",       65.38,   35, 4, 12, Cat::TransitionMetal,     "[Ar] 3d¹⁰ 4s²", {2, 8, 18, 2});
    add(31,  "Ga", "Gálio",       69.723,  39, 4, 13, Cat::PostTransitionMetal, "[Ar] 3d¹⁰ 4s² 4p¹", {2, 8, 18, 3});
    add(32,  "Ge", "Germânio",    72.630,  41, 4, 14, Cat::Metalloid,           "[Ar] 3d¹⁰ 4s² 4p²", {2, 8, 18, 4});
    add(33,  "As", "Arsênio",     74.922,  42, 4, 15, Cat::Metalloid,           "[Ar] 3d¹⁰ 4s² 4p³", {2, 8, 18, 5});
    add(34,  "Se", "Selênio",     78.971,  45, 4, 16, Cat::ReactiveNonmetal,    "[Ar] 3d¹⁰ 4s² 4p⁴", {2, 8, 18, 6});
    add(35,  "Br", "Bromo",       79.904,  45, 4, 17, Cat::ReactiveNonmetal,    "[Ar] 3d¹⁰ 4s² 4p⁵", {2, 8, 18, 7});
    add(36,  "Kr", "Criptônio",   83.798,  48, 4, 18, Cat::NobleGas,            "[Ar] 3d¹⁰ 4s² 4p⁶", {2, 8, 18, 8});

    // Período 5
    add(37,  "Rb", "Rubídio",     85.468,  48, 5, 1,  Cat::AlkaliMetal,         "[Kr] 5s¹", {2, 8, 18, 8, 1});
    add(38,  "Sr", "Estrôncio",   87.62,   50, 5, 2,  Cat::AlkalineEarthMetal,  "[Kr] 5s²", {2, 8, 18, 8, 2});
    add(39,  "Y",  "Ítrio",       88.906,  50, 5, 3,  Cat::TransitionMetal,     "[Kr] 4d¹ 5s²", {2, 8, 18, 9, 2});
    add(40,  "Zr", "Zircônio",    91.224,  51, 5, 4,  Cat::TransitionMetal,     "[Kr] 4d² 5s²", {2, 8, 18, 10, 2});
    add(41,  "Nb", "Nióbio",      92.906,  52, 5, 5,  Cat::TransitionMetal,     "[Kr] 4d⁴ 5s¹", {2, 8, 18, 12, 1});
    add(42,  "Mo", "Molibdênio",  95.95,   54, 5, 6,  Cat::TransitionMetal,     "[Kr] 4d⁵ 5s¹", {2, 8, 18, 13, 1});
    add(43,  "Tc", "Tecnécio",    98.0,    55, 5, 7,  Cat::TransitionMetal,     "[Kr] 4d⁵ 5s²", {2, 8, 18, 13, 2});
    add(44,  "Ru", "Rutênio",     101.07,  57, 5, 8,  Cat::TransitionMetal,     "[Kr] 4d⁷ 5s¹", {2, 8, 18, 15, 1});
    add(45,  "Rh", "Ródio",       102.91,  58, 5, 9,  Cat::TransitionMetal,     "[Kr] 4d⁸ 5s¹", {2, 8, 18, 16, 1});
    add(46,  "Pd", "Paládio",     106.42,  60, 5, 10, Cat::TransitionMetal,     "[Kr] 4d¹⁰", {2, 8, 18, 18});
    add(47,  "Ag", "Prata",       107.87,  61, 5, 11, Cat::TransitionMetal,     "[Kr] 4d¹⁰ 5s¹", {2, 8, 18, 18, 1});
    add(48,  "Cd", "Cádmio",      112.41,  64, 5, 12, Cat::TransitionMetal,     "[Kr] 4d¹⁰ 5s²", {2, 8, 18, 18, 2});
    add(49,  "In", "Índio",       114.82,  66, 5, 13, Cat::PostTransitionMetal, "[Kr] 4d¹⁰ 5s² 5p¹", {2, 8, 18, 18, 3});
    add(50,  "Sn", "Estanho",     118.71,  69, 5, 14, Cat::PostTransitionMetal, "[Kr] 4d¹⁰ 5s² 5p²", {2, 8, 18, 18, 4});
    add(51,  "Sb", "Antimônio",   121.76,  71, 5, 15, Cat::Metalloid,           "[Kr] 4d¹⁰ 5s² 5p³", {2, 8, 18, 18, 5});
    add(52,  "Te", "Telúrio",     127.60,  76, 5, 16, Cat::Metalloid,           "[Kr] 4d¹⁰ 5s² 5p⁴", {2, 8, 18, 18, 6});
    add(53,  "I",  "Iodo",        126.90,  74, 5, 17, Cat::ReactiveNonmetal,    "[Kr] 4d¹⁰ 5s² 5p⁵", {2, 8, 18, 18, 7});
    add(54,  "Xe", "Xenônio",     131.29,  77, 5, 18, Cat::NobleGas,            "[Kr] 4d¹⁰ 5s² 5p⁶", {2, 8, 18, 18, 8});

    // Período 6 (inclui Lantanídeos 57-71)
    add(55,  "Cs", "Césio",       132.91,  78, 6, 1,  Cat::AlkaliMetal,         "[Xe] 6s¹", {2, 8, 18, 18, 8, 1});
    add(56,  "Ba", "Bário",       137.33,  81, 6, 2,  Cat::AlkalineEarthMetal,  "[Xe] 6s²", {2, 8, 18, 18, 8, 2});
    add(57,  "La", "Lantânio",    138.91,  82, 6, 3,  Cat::Lanthanide,          "[Xe] 5d¹ 6s²", {2, 8, 18, 18, 9, 2});
    add(58,  "Ce", "Cério",       140.12,  82, 6, 0,  Cat::Lanthanide,          "[Xe] 4f¹ 5d¹ 6s²", {2, 8, 18, 19, 9, 2});
    add(59,  "Pr", "Praseodímio", 140.91,  82, 6, 0,  Cat::Lanthanide,          "[Xe] 4f³ 6s²", {2, 8, 18, 21, 8, 2});
    add(60,  "Nd", "Neodímio",    144.24,  84, 6, 0,  Cat::Lanthanide,          "[Xe] 4f⁴ 6s²", {2, 8, 18, 22, 8, 2});
    add(61,  "Pm", "Promécio",    145.0,   84, 6, 0,  Cat::Lanthanide,          "[Xe] 4f⁵ 6s²", {2, 8, 18, 23, 8, 2});
    add(62,  "Sm", "Samário",     150.36,  88, 6, 0,  Cat::Lanthanide,          "[Xe] 4f⁶ 6s²", {2, 8, 18, 24, 8, 2});
    add(63,  "Eu", "Európio",     151.96,  89, 6, 0,  Cat::Lanthanide,          "[Xe] 4f⁷ 6s²", {2, 8, 18, 25, 8, 2});
    add(64,  "Gd", "Gadolínio",   157.25,  93, 6, 0,  Cat::Lanthanide,          "[Xe] 4f⁷ 5d¹ 6s²", {2, 8, 18, 25, 9, 2});
    add(65,  "Tb", "Térbio",      158.93,  94, 6, 0,  Cat::Lanthanide,          "[Xe] 4f⁹ 6s²", {2, 8, 18, 27, 8, 2});
    add(66,  "Dy", "Disprósio",   162.50,  97, 6, 0,  Cat::Lanthanide,          "[Xe] 4f¹⁰ 6s²", {2, 8, 18, 28, 8, 2});
    add(67,  "Ho", "Hólmio",      164.93,  98, 6, 0,  Cat::Lanthanide,          "[Xe] 4f¹¹ 6s²", {2, 8, 18, 29, 8, 2});
    add(68,  "Er", "Érbio",       167.26,  99, 6, 0,  Cat::Lanthanide,          "[Xe] 4f¹² 6s²", {2, 8, 18, 30, 8, 2});
    add(69,  "Tm", "Túlio",       168.93,  100,6, 0,  Cat::Lanthanide,          "[Xe] 4f¹³ 6s²", {2, 8, 18, 31, 8, 2});
    add(70,  "Yb", "Itérbio",     173.05,  103,6, 0,  Cat::Lanthanide,          "[Xe] 4f¹⁴ 6s²", {2, 8, 18, 32, 8, 2});
    add(71,  "Lu", "Lutécio",     174.97,  104,6, 0,  Cat::Lanthanide,          "[Xe] 4f¹⁴ 5d¹ 6s²", {2, 8, 18, 32, 9, 2});
    add(72,  "Hf", "Háfnio",      178.49,  106,6, 4,  Cat::TransitionMetal,     "[Xe] 4f¹⁴ 5d² 6s²", {2, 8, 18, 32, 10, 2});
    add(73,  "Ta", "Tântalo",     180.95,  108,6, 5,  Cat::TransitionMetal,     "[Xe] 4f¹⁴ 5d³ 6s²", {2, 8, 18, 32, 11, 2});
    add(74,  "W",  "Tungstênio",  183.84,  110,6, 6,  Cat::TransitionMetal,     "[Xe] 4f¹⁴ 5d⁴ 6s²", {2, 8, 18, 32, 12, 2});
    add(75,  "Re", "Rênio",       186.21,  111,6, 7,  Cat::TransitionMetal,     "[Xe] 4f¹⁴ 5d⁵ 6s²", {2, 8, 18, 32, 13, 2});
    add(76,  "Os", "Ósmio",       190.23,  114,6, 8,  Cat::TransitionMetal,     "[Xe] 4f¹⁴ 5d⁶ 6s²", {2, 8, 18, 32, 14, 2});
    add(77,  "Ir", "Irídio",      192.22,  115,6, 9,  Cat::TransitionMetal,     "[Xe] 4f¹⁴ 5d⁷ 6s²", {2, 8, 18, 32, 15, 2});
    add(78,  "Pt", "Platina",     195.08,  117,6, 10, Cat::TransitionMetal,     "[Xe] 4f¹⁴ 5d⁹ 6s¹", {2, 8, 18, 32, 17, 1});
    add(79,  "Au", "Ouro",        196.97,  118,6, 11, Cat::TransitionMetal,     "[Xe] 4f¹⁴ 5d¹⁰ 6s¹", {2, 8, 18, 32, 18, 1});
    add(80,  "Hg", "Mercúrio",    200.59,  121,6, 12, Cat::TransitionMetal,     "[Xe] 4f¹⁴ 5d¹⁰ 6s²", {2, 8, 18, 32, 18, 2});
    add(81,  "Tl", "Tálio",       204.38,  123,6, 13, Cat::PostTransitionMetal, "[Xe] 4f¹⁴ 5d¹⁰ 6s² 6p¹", {2, 8, 18, 32, 18, 3});
    add(82,  "Pb", "Chumbo",      207.2,   125,6, 14, Cat::PostTransitionMetal, "[Xe] 4f¹⁴ 5d¹⁰ 6s² 6p²", {2, 8, 18, 32, 18, 4});
    add(83,  "Bi", "Bismuto",     208.98,  126,6, 15, Cat::PostTransitionMetal, "[Xe] 4f¹⁴ 5d¹⁰ 6s² 6p³", {2, 8, 18, 32, 18, 5});
    add(84,  "Po", "Polônio",     209.0,   125,6, 16, Cat::PostTransitionMetal, "[Xe] 4f¹⁴ 5d¹⁰ 6s² 6p⁴", {2, 8, 18, 32, 18, 6});
    add(85,  "At", "Astato",      210.0,   125,6, 17, Cat::Metalloid,           "[Xe] 4f¹⁴ 5d¹⁰ 6s² 6p⁵", {2, 8, 18, 32, 18, 7});
    add(86,  "Rn", "Radônio",     222.0,   136,6, 18, Cat::NobleGas,            "[Xe] 4f¹⁴ 5d¹⁰ 6s² 6p⁶", {2, 8, 18, 32, 18, 8});

    // Período 7 (inclui Actinídeos 89-103)
    add(87,  "Fr", "Frâncio",     223.0,   136,7, 1,  Cat::AlkaliMetal,         "[Rn] 7s¹", {2, 8, 18, 32, 18, 8, 1});
    add(88,  "Ra", "Rádio",       226.0,   138,7, 2,  Cat::AlkalineEarthMetal,  "[Rn] 7s²", {2, 8, 18, 32, 18, 8, 2});
    add(89,  "Ac", "Actínio",     227.0,   138,7, 3,  Cat::Actinide,            "[Rn] 6d¹ 7s²", {2, 8, 18, 32, 18, 9, 2});
    add(90,  "Th", "Tório",       232.04,  142,7, 0,  Cat::Actinide,            "[Rn] 6d² 7s²", {2, 8, 18, 32, 18, 10, 2});
    add(91,  "Pa", "Protactínio", 231.04,  140,7, 0,  Cat::Actinide,            "[Rn] 5f² 6d¹ 7s²", {2, 8, 18, 32, 20, 9, 2});
    add(92,  "U",  "Urânio",      238.03,  146,7, 0,  Cat::Actinide,            "[Rn] 5f³ 6d¹ 7s²", {2, 8, 18, 32, 21, 9, 2});
    add(93,  "Np", "Netúnio",     237.0,   144,7, 0,  Cat::Actinide,            "[Rn] 5f⁴ 6d¹ 7s²", {2, 8, 18, 32, 22, 9, 2});
    add(94,  "Pu", "Plutônio",    244.0,   150,7, 0,  Cat::Actinide,            "[Rn] 5f⁶ 7s²", {2, 8, 18, 32, 24, 8, 2});
    add(95,  "Am", "Amerício",    243.0,   148,7, 0,  Cat::Actinide,            "[Rn] 5f⁷ 7s²", {2, 8, 18, 32, 25, 8, 2});
    add(96,  "Cm", "Cúrio",       247.0,   151,7, 0,  Cat::Actinide,            "[Rn] 5f⁷ 6d¹ 7s²", {2, 8, 18, 32, 25, 9, 2});
    add(97,  "Bk", "Berquélio",   247.0,   150,7, 0,  Cat::Actinide,            "[Rn] 5f⁹ 7s²", {2, 8, 18, 32, 27, 8, 2});
    add(98,  "Cf", "Califórnio",  251.0,   153,7, 0,  Cat::Actinide,            "[Rn] 5f¹⁰ 7s²", {2, 8, 18, 32, 28, 8, 2});
    add(99,  "Es", "Einstênio",   252.0,   153,7, 0,  Cat::Actinide,            "[Rn] 5f¹¹ 7s²", {2, 8, 18, 32, 29, 8, 2});
    add(100, "Fm", "Férmio",      257.0,   157,7, 0,  Cat::Actinide,            "[Rn] 5f¹² 7s²", {2, 8, 18, 32, 30, 8, 2});
    add(101, "Md", "Mendelévio",  258.0,   157,7, 0,  Cat::Actinide,            "[Rn] 5f¹³ 7s²", {2, 8, 18, 32, 31, 8, 2});
    add(102, "No", "Nobélio",     259.0,   157,7, 0,  Cat::Actinide,            "[Rn] 5f¹⁴ 7s²", {2, 8, 18, 32, 32, 8, 2});
    add(103, "Lr", "Laurêncio",   266.0,   163,7, 0,  Cat::Actinide,            "[Rn] 5f¹⁴ 7s² 7p¹", {2, 8, 18, 32, 32, 8, 3});
    add(104, "Rf", "Rutherfórdio",267.0,   163,7, 4,  Cat::TransitionMetal,     "[Rn] 5f¹⁴ 6d² 7s²", {2, 8, 18, 32, 32, 10, 2});
    add(105, "Db", "Dúbnio",      268.0,   163,7, 5,  Cat::TransitionMetal,     "[Rn] 5f¹⁴ 6d³ 7s²", {2, 8, 18, 32, 32, 11, 2});
    add(106, "Sg", "Seabórgio",   269.0,   163,7, 6,  Cat::TransitionMetal,     "[Rn] 5f¹⁴ 6d⁴ 7s²", {2, 8, 18, 32, 32, 12, 2});
    add(107, "Bh", "Bóhrio",      270.0,   163,7, 7,  Cat::TransitionMetal,     "[Rn] 5f¹⁴ 6d⁵ 7s²", {2, 8, 18, 32, 32, 13, 2});
    add(108, "Hs", "Hássio",      277.0,   169,7, 8,  Cat::TransitionMetal,     "[Rn] 5f¹⁴ 6d⁶ 7s²", {2, 8, 18, 32, 32, 14, 2});
    add(109, "Mt", "Meitnério",   278.0,   169,7, 9,  Cat::Unknown,             "[Rn] 5f¹⁴ 6d⁷ 7s²", {2, 8, 18, 32, 32, 15, 2});
    add(110, "Ds", "Darmstádio",  281.0,   171,7, 10, Cat::Unknown,             "[Rn] 5f¹⁴ 6d⁸ 7s²", {2, 8, 18, 32, 32, 16, 2});
    add(111, "Rg", "Roentgênio",  282.0,   171,7, 11, Cat::Unknown,             "[Rn] 5f¹⁴ 6d⁹ 7s²", {2, 8, 18, 32, 32, 17, 2});
    add(112, "Cn", "Copernício",  285.0,   173,7, 12, Cat::TransitionMetal,     "[Rn] 5f¹⁴ 6d¹⁰ 7s²", {2, 8, 18, 32, 32, 18, 2});
    add(113, "Nh", "Nihônio",     286.0,   173,7, 13, Cat::Unknown,             "[Rn] 5f¹⁴ 6d¹⁰ 7s² 7p¹", {2, 8, 18, 32, 32, 18, 3});
    add(114, "Fl", "Fleróvio",    289.0,   175,7, 14, Cat::PostTransitionMetal, "[Rn] 5f¹⁴ 6d¹⁰ 7s² 7p²", {2, 8, 18, 32, 32, 18, 4});
    add(115, "Mc", "Moscóvio",    290.0,   175,7, 15, Cat::Unknown,             "[Rn] 5f¹⁴ 6d¹⁰ 7s² 7p³", {2, 8, 18, 32, 32, 18, 5});
    add(116, "Lv", "Livermório",  293.0,   177,7, 16, Cat::Unknown,             "[Rn] 5f¹⁴ 6d¹⁰ 7s² 7p⁴", {2, 8, 18, 32, 32, 18, 6});
    add(117, "Ts", "Tennesso",    294.0,   177,7, 17, Cat::Unknown,             "[Rn] 5f¹⁴ 6d¹⁰ 7s² 7p⁵", {2, 8, 18, 32, 32, 18, 7});
    add(118, "Og", "Oganessônio", 294.0,   176,7, 18, Cat::Unknown,             "[Rn] 5f¹⁴ 6d¹⁰ 7s² 7p⁶", {2, 8, 18, 32, 32, 18, 8});
}

} // namespace atomic_lab::core
