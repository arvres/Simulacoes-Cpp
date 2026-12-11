#include "AtomicStructure.h"
#include <sstream>
#include <iomanip>
#include <algorithm>

// ============ IMPLEMENTAÇÃO DA CLASSE Atom ============

Atom::Atom() {}

Atom::Atom(int atomicNumber, int neutrons, int electrons, 
           const std::string& symbol, const std::string& name) 
    : baseNuclide(atomicNumber, neutrons, symbol, name) {}

void Atom::setNeutrons(int n) {
    baseNuclide.neutrons = n;
    baseNuclide.massNumber = baseNuclide.protons + n;
}

void Atom::setElectrons(int e) {
    baseNuclide.electrons = e;
}

void Atom::addNeutrons(int n) {
    baseNuclide.neutrons += n;
    baseNuclide.massNumber += n;
}

void Atom::removeNeutrons(int n) {
    if (baseNuclide.neutrons >= n) {
        baseNuclide.neutrons -= n;
        baseNuclide.massNumber -= n;
    }
}

void Atom::addElectrons(int e) {
    baseNuclide.electrons += e;
}

void Atom::removeElectrons(int e) {
    if (baseNuclide.electrons >= e) {
        baseNuclide.electrons -= e;
    }
}

void Atom::generateVariations() {
    variations.clear();
    
    int maxNeutrons = baseNuclide.neutrons + 10;
    int minNeutrons = std::max(0, baseNuclide.neutrons - 5);
    int maxElectrons = baseNuclide.electrons + 10;
    int minElectrons = std::max(0, baseNuclide.electrons - 5);
    
    for (int n = minNeutrons; n <= maxNeutrons; ++n) {
        for (int e = minElectrons; e <= maxElectrons; ++e) {
            Nuclide var = baseNuclide;
            var.neutrons = n;
            var.electrons = e;
            var.massNumber = baseNuclide.protons + n;
            
            // Calcular estabilidade
            double distToNeutral = std::abs(e - baseNuclide.protons);
            double distToStableN = std::abs(n - std::round(baseNuclide.protons * 1.5));
            var.stability = 1.0 - (distToNeutral * 0.05 + distToStableN * 0.03);
            if (var.stability < 0.1) var.stability = 0.1;
            
            variations.push_back(var);
        }
    }
}

std::string Atom::toString() const {
    std::ostringstream oss;
    oss << "[" << baseNuclide.symbol << " " 
        << std::setw(2) << baseNuclide.protons << "^" 
        << std::setw(3) << baseNuclide.massNumber << "]";
    return oss.str();
}

std::string Atom::toDetailedString() const {
    std::ostringstream oss;
    oss << "Átomo: " << baseNuclide.name << "\n";
    oss << "Símbolo: " << baseNuclide.symbol << "\n";
    oss << "Número Atômico: " << baseNuclide.atomicNumber << "\n";
    oss << "Prótons: " << baseNuclide.protons << "\n";
    oss << "Nêutrons: " << baseNuclide.neutrons << "\n";
    oss << "Elétrons: " << baseNuclide.electrons << "\n";
    oss << "Número de Massa: " << baseNuclide.massNumber << "\n";
    oss << "Carga: " << (baseNuclide.protons - baseNuclide.electrons) << "e\n";
    oss << "Estabilidade: " << std::fixed << std::setprecision(2) 
        << baseNuclide.stability * 100 << "%\n";
    return oss.str();
}

// ============ IMPLEMENTAÇÃO DA CLASSE PeriodicTable ============

PeriodicTable::PeriodicTable() {
    // Elementos principais da tabela periódica
    elements[1]  = Nuclide(1, 0,  "H",  "Hidrogênio", 0.95);
    elements[2]  = Nuclide(2, 2,  "He", "Hélio", 0.98);
    elements[3]  = Nuclide(3, 3,  "Li", "Lítio", 0.92);
    elements[4]  = Nuclide(4, 4,  "Be", "Bério", 0.50);
    elements[5]  = Nuclide(5, 4,  "B",  "Boro", 0.92);
    elements[6]  = Nuclide(6, 6,  "C",  "Carbono", 0.95);
    elements[7]  = Nuclide(7, 7,  "N",  "Nitrógeno", 0.98);
    elements[8]  = Nuclide(8, 8,  "O",  "Oxigênio", 0.99);
    elements[9]  = Nuclide(9, 10, "F",  "Fluor", 0.95);
    elements[10] = Nuclide(10, 12, "Ne", "Neônio", 1.00);
    elements[11] = Nuclide(11, 14, "Na", "Sódio", 0.92);
    elements[12] = Nuclide(12, 15, "Mg", "Magnésio", 0.95);
    elements[13] = Nuclide(13, 16, "Al", "Alumínio", 0.92);
    elements[14] = Nuclide(14, 18, "Si", "Silício", 0.92);
    elements[15] = Nuclide(15, 19, "P",  "Fósforo", 0.95);
    elements[16] = Nuclide(16, 20, "S",  "Enxofre", 0.98);
    elements[17] = Nuclide(17, 21, "Cl", "Cloro", 0.95);
    elements[18] = Nuclide(18, 22, "Ar", "Argônio", 1.00);
    elements[19] = Nuclide(19, 24, "K",  "Potássio", 0.90);
    elements[20] = Nuclide(20, 25, "Ca", "Cálcio", 0.97);
    elements[26] = Nuclide(26, 28, "Fe", "Ferro", 0.95);
    elements[29] = Nuclide(29, 31, "Cu", "Cobre", 0.98);
    elements[47] = Nuclide(47, 53, "Ag", "Prata", 0.99);
    elements[79] = Nuclide(79, 110, "Au", "Ouro", 0.98);
    elements[82] = Nuclide(82, 110, "Pb", "Chumbo", 0.50);
    elements[92] = Nuclide(92, 140,"U",  "Urânio", 0.25);
    elements[79] = Nuclide(79, 110, "Au", "Ouro", 0.98);
    elements[26] = Nuclide(26, 56, "Fe", "Ferro", 0.95);
    elements[47] = Nuclide(47, 107, "Ag", "Prata", 0.99);
    elements[29] = Nuclide(29, 63, "Cu", "Cobre", 0.98);
    elements[13] = Nuclide(13, 27, "Al", "Alumínio", 0.92);
    elements[14] = Nuclide(14, 28, "Si", "Silício", 0.92);
    elements[15] = Nuclide(15, 31, "P",  "Fósforo", 0.95);
    elements[16] = Nuclide(16, 32, "S",  "Enxofre", 0.98);
    elements[17] = Nuclide(17, 35, "Cl", "Cloro", 0.95);
    elements[18] = Nuclide(18, 36, "Ar", "Argônio", 1.00);
    elements[79] = Nuclide(79, 191, "Au", "Ouro", 0.98);
    elements[82] = Nuclide(82, 204, "Pb", "Chumbo", 0.50);
    elements[23] = Nuclide(23, 63, "V",  "Vanádio", 0.85);
    elements[24] = Nuclide(24, 50, "Cr", "Cromo", 0.82);
    elements[25] = Nuclide(25, 55, "Mn", "Manganésio", 0.80);
    elements[27] = Nuclide(27, 58, "Co", "Cobalto", 0.88);
    elements[28] = Nuclide(28, 59, "Ni", "Níquel", 0.92);
    elements[39] = Nuclide(39, 81, "Y",  "Ítrio", 0.92);
    elements[40] = Nuclide(40, 89, "Zr", "Zircônio", 0.92);
    elements[33] = Nuclide(33, 67, "As", "Arsênio", 0.80);
    elements[34] = Nuclide(34, 70, "Se", "Selênio", 0.85);
    elements[35] = Nuclide(35, 73, "Br", "Bromo", 0.85);
    elements[36] = Nuclide(36, 76, "Kr", "Criptônio", 1.00);
    elements[46] = Nuclide(46, 98, "Ag", "Prata", 0.99);
    elements[50] = Nuclide(50, 100, "Sn", "Estanho", 0.85);
    elements[55] = Nuclide(55, 120, "Cs", "Césio", 0.95);
    elements[56] = Nuclide(56, 121, "Ba", "Bário", 0.98);
    elements[81] = Nuclide(81, 192, "Tl", "Tálio", 0.90);
    elements[83] = Nuclide(83, 201, "Bi", "Bismuto", 0.98);
    elements[84] = Nuclide(84, 206, "Po", "Polônio", 0.30);
    elements[85] = Nuclide(85, 206, "At", "Astato", 0.40);
    elements[86] = Nuclide(86, 204, "Rn", "Radônio", 0.30);
}

Nuclide PeriodicTable::getElement(int atomicNumber) const {
    auto it = elements.find(atomicNumber);
    if (it != elements.end()) {
        return it->second;
    }
    return Nuclide();
}

Nuclide PeriodicTable::getElement(const std::string& symbol) const {
    for (const auto& pair : elements) {
        if (pair.second.symbol == symbol) {
            return pair.second;
        }
    }
    return Nuclide();
}

std::string PeriodicTable::getElementName(int atomicNumber) const {
    auto it = elements.find(atomicNumber);
    if (it != elements.end()) {
        return it->second.name;
    }
    return "Desconhecido";
}

std::string PeriodicTable::getElementSymbol(int atomicNumber) const {
    auto it = elements.find(atomicNumber);
    if (it != elements.end()) {
        return it->second.symbol;
    }
    return "?";
}

std::string PeriodicTable::toTableString() const {
    std::ostringstream oss;
    oss << "\n┌─────────────────────────────────────────────────────────────────────┐\n";
    oss << "│                    TABELA PERIÓDICA (Elementos)                    │\n";
    oss << "├─────────────────────────────────────────────────────────────────────┤\n";
    oss << "  Símbolo    Nº Atômico    Nome Elementar                        │\n";
    
    for (const auto& pair : elements) {
        const Nuclide& e = pair.second;
        oss << "  " << std::setw(8) << e.symbol << "     " 
            << std::setw(2) << e.atomicNumber << "          " 
            << std::setw(35) << std::left << e.name << "\n";
    }
    oss << "└─────────────────────────────────────────────────────────────────────┘\n";
    return oss.str();
}

std::string PeriodicTable::toTableFormatted() const {
    std::ostringstream oss;
    oss << "\n┌─────────────────────────────────────────────────────────────────────┐\n";
    oss << "│                    TABELA PERIÓDICA (Elementos)                    │\n";
    oss << "├────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┬────┤\n";
    oss << "│ H  │ He │ Li │ Be │ B  │ C  │ N  │ O  │ F  │ Ne │ Na │ Mg │ Al │ Si │\n";
    oss << "├────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┤\n";
    oss << "│ P  │ S  │ Cl │ Ar │ K  │ Ca │ Sc │ Ti │ V  │ Cr │ Mn │ Fe │ Co │ Ni │\n";
    oss << "├────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┤\n";
    oss << "│ Cu │ Zn │ Ga │ Ge │ As │ Se │ Br │ Kr │ Rb │ Sr │ Y  │ Zr │ Nb │ Mo │\n";
    oss << "├────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┼────┤\n";
    oss << "│ Tc │ Ru │ Rh │ Pd │ Ag │ Cd │ In │ Sn │ Sb │ Te │ I  │ Xe │ Cs │ Ba │\n";
    oss << "├────────────────────────────────────────────────────────────────────┤\n";
    oss << "│                           Lu, Hf, W, Os, Ir, Pt, Au, Hg           │\n";
    oss << "├────────────────────────────────────────────────────────────────────┤\n";
    oss << "│                           Tl, Pb, Bi, Po, At, Rn, Fr, Ra          │\n";
    oss << "├────────────────────────────────────────────────────────────────────┤\n";
    oss << "│                          Rf, Db, Sg, Bh, Hs, Mt, Ds, Rg, Cn     │\n";
    oss << "├────────────────────────────────────────────────────────────────────┤\n";
    oss << "│                          Nh, Fl, Mc, Lv, Ts, Og                   │\n";
    oss << "└─────────────────────────────────────────────────────────────────────┘\n";
    return oss.str();
}