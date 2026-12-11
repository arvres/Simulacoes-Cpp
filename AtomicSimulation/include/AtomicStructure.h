#ifndef ATOMIC_STRUCTURE_H
#define ATOMIC_STRUCTURE_H

#include <string>
#include <vector>
#include <map>
#include <set>
#include <cmath>

// Estrutura para um nuclideo (variação de um átomo)
struct Nuclide {
    int atomicNumber;      // Número atômico (prótons)
    int massNumber;        // Número massa (prótons + nêutrons)
    int neutrons;
    int protons;
    int electrons;
    std::string symbol;
    std::string name;
    double stability;      // 0.0 a 1.0 - probabilidade de estabilidade
    
    Nuclide() : atomicNumber(0), massNumber(0), neutrons(0), protons(0), 
                electrons(0), stability(1.0) {}
    
    Nuclide(int Z, int N, const std::string& sym, const std::string& n, double stab = 1.0)
        : atomicNumber(Z), protons(Z), neutrons(N), massNumber(Z + N),
          electrons(Z), symbol(sym), name(n), stability(stab) {}
};

// Estrutura para um átomo
class Atom {
private:
    Nuclide baseNuclide;
    std::vector<Nuclide> variations;  // Variações com diferentes elétrons e nêutrons
    
public:
    Atom();
    Atom(int atomicNumber, int neutrons, int electrons, 
         const std::string& symbol, const std::string& name);
    
    // Getters
    int getAtomicNumber() const { return baseNuclide.atomicNumber; }
    int getNeutrons() const { return baseNuclide.neutrons; }
    int getElectrons() const { return baseNuclide.electrons; }
    int getProtons() const { return baseNuclide.protons; }
    int getMassNumber() const { return baseNuclide.massNumber; }
    std::string getSymbol() const { return baseNuclide.symbol; }
    std::string getName() const { return baseNuclide.name; }
    double getStability() const { return baseNuclide.stability; }
    const std::vector<Nuclide>& getVariations() const { return variations; }
    
    // Setters
    void setNeutrons(int n);
    void setElectrons(int e);
    void addNeutrons(int n);
    void removeNeutrons(int n);
    void addElectrons(int e);
    void removeElectrons(int e);
    
    // Variações
    void generateVariations();
    
    // Display
    std::string toString() const;
    std::string toDetailedString() const;
};

// Tabela Periódica
class PeriodicTable {
private:
    std::map<int, Nuclide> elements;  // Número atômico -> elemento
    
public:
    PeriodicTable();
    
    // Busca por elemento
    Nuclide getElement(int atomicNumber) const;
    Nuclide getElement(const std::string& symbol) const;
    std::string getElementName(int atomicNumber) const;
    std::string getElementSymbol(int atomicNumber) const;
    
    // Display
    std::string toTableString() const;
    std::string toTableFormatted() const;
    int getElementCount() const { return elements.size(); }
};

#endif // ATOMIC_STRUCTURE_H