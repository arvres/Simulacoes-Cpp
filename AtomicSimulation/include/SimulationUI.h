#ifndef SIMULATION_UI_H
#define SIMULATION_UI_H

#include "AtomicStructure.h"
#include <vector>

class SimulationUI {
private:
    PeriodicTable periodicTable;
    std::vector<Atom> atoms;
    Atom* currentAtom;
    
public:
    SimulationUI();
    ~SimulationUI();
    
    void showHUD();
    void showPeriodicTable();
    void showAtomDetails();
    void showVariations();
    
    void addNewAtom();
    void modifyNeutrons();
    void modifyElectrons();
    void showVariationsMenu();
    
    bool loadElement();
    void run();
    
private:
    void clearScreen();
    void pressAnyKey();
    int getMenuChoice(int min, int max);
};

#endif // SIMULATION_UI_H