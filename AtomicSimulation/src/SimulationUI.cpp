#include "SimulationUI.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include <iomanip>

SimulationUI::SimulationUI() : currentAtom(nullptr) {}

SimulationUI::~SimulationUI() {}

void SimulationUI::clearScreen() {
    std::system("cls");
}

void SimulationUI::pressAnyKey() {
    std::cout << "\nPressione Enter para continuar...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

int SimulationUI::getMenuChoice(int min, int max) {
    int choice;
    while (true) {
        std::cout << "Escolha (" << min << "-" << max << "): ";
        if (std::cin >> choice && choice >= min && choice <= max) {
            break;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Escolha invalida! Tente novamente.\n";
    }
    return choice;
}

bool SimulationUI::loadElement() {
    clearScreen();
    std::cout << periodicTable.toTableFormatted();
    std::cout << "\nDigite o numero atômico do elemento (ou 0 para voltar): ";
    int atNum;
    std::cin >> atNum;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    if (atNum == 0) return false;
    
    Nuclide element = periodicTable.getElement(atNum);
    if (element.atomicNumber > 0) {
        currentAtom = new Atom(element.atomicNumber, element.neutrons, element.electrons,
                               element.symbol, element.name);
        std::cout << "\nElemento carregado com sucesso!\n";
        std::cout << currentAtom->toDetailedString() << std::endl;
        return true;
    }
    std::cout << "Elemento nao encontrado!\n";
    return false;
}

void SimulationUI::showHUD() {
    clearScreen();
    std::cout << "=== SIMULACAO ATOMICA ===\n";
    std::cout << "Elemento atual: " << (currentAtom ? currentAtom->getSymbol().c_str() : "Nenhum") << "\n";
    std::cout << "Prótons: " << (currentAtom ? currentAtom->getProtons() : 0) << "\n";
    std::cout << "Nêutrons: " << (currentAtom ? currentAtom->getNeutrons() : 0) << "\n";
    std::cout << "Elétrons: " << (currentAtom ? currentAtom->getElectrons() : 0) << "\n";
    std::cout << "=========================\n";
}

void SimulationUI::showPeriodicTable() {
    clearScreen();
    std::cout << periodicTable.toTableFormatted() << std::endl;
}

void SimulationUI::showAtomDetails() {
    if (!currentAtom) {
        std::cout << "Nenhum elemento carregado!\n";
        pressAnyKey();
        return;
    }
    clearScreen();
    std::cout << currentAtom->toDetailedString() << std::endl;
    pressAnyKey();
}

void SimulationUI::showVariations() {
    if (!currentAtom) {
        std::cout << "Nenhum elemento carregado!\n";
        pressAnyKey();
        return;
    }
    
    clearScreen();
    std::cout << "=== VARIAÇÕES DO ÁTOMOS ===\n";
    std::cout << "Mostrando variações com diferentes elétrons e nêutrons:\n\n";
    
    currentAtom->generateVariations();
    const std::vector<Nuclide>& variations = currentAtom->getVariations();
    
    for (size_t i = 0; i < variations.size(); ++i) {
        const Nuclide& var = variations[i];
        std::cout << "[" << i << "] " << var.symbol 
                  << " Z=" << var.atomicNumber 
                  << " A=" << var.massNumber 
                  << " p=" << var.protons 
                  << " n=" << var.neutrons 
                  << " e=" << var.electrons
                  << " Carga=" << (var.protons - var.electrons) << "e"
                  << " Estabilidade=" << std::fixed << std::setprecision(1) << var.stability * 100 << "%"
                  << std::endl;
    }
    
    std::cout << "\nTotal de variações: " << variations.size() << std::endl;
    pressAnyKey();
}

void SimulationUI::addNewAtom() {
    showPeriodicTable();
    std::cout << "\nDigite o número atômico para criar um novo átomo: ";
    int atNum;
    std::cin >> atNum;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    Nuclide element = periodicTable.getElement(atNum);
    if (element.atomicNumber > 0) {
        atoms.push_back(Atom(element.atomicNumber, element.neutrons, element.electrons,
                              element.symbol, element.name));
        currentAtom = &atoms.back();
        std::cout << "\nÁtomo criado com sucesso!\n";
        std::cout << currentAtom->toDetailedString() << std::endl;
    } else {
        std::cout << "Elemento inválido!\n";
    }
    pressAnyKey();
}

void SimulationUI::modifyNeutrons() {
    if (!currentAtom) {
        std::cout << "Nenhum elemento carregado!\n";
        pressAnyKey();
        return;
    }
    
    clearScreen();
    std::cout << "=== MODIFICAR NÊUTRONS ===\n";
    std::cout << "1. Adicionar nêutrons\n";
    std::cout << "2. Remover nêutrons\n";
    std::cout << "3. Voltar\n";
    int choice = getMenuChoice(1, 3);
    
    if (choice == 3) return;
    
    std::cout << "Quantos nêutrons? ";
    int n;
    std::cin >> n;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    if (choice == 1) {
        currentAtom->addNeutrons(n);
        std::cout << "\nAdicionados " << n << " nêutrons.\n";
    } else {
        currentAtom->removeNeutrons(n);
        std::cout << "\nRemovidos " << n << " nêutrons.\n";
    }
    
    std::cout << currentAtom->toDetailedString() << std::endl;
    pressAnyKey();
}

void SimulationUI::modifyElectrons() {
    if (!currentAtom) {
        std::cout << "Nenhum elemento carregado!\n";
        pressAnyKey();
        return;
    }
    
    clearScreen();
    std::cout << "=== MODIFICAR ELETRONS ===\n";
    std::cout << "1. Adicionar elétrons\n";
    std::cout << "2. Remover elétrons\n";
    std::cout << "3. Voltar\n";
    int choice = getMenuChoice(1, 3);
    
    if (choice == 3) return;
    
    std::cout << "Quantos elétrons? ";
    int e;
    std::cin >> e;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    if (choice == 1) {
        currentAtom->addElectrons(e);
        std::cout << "\nAdicionados " << e << " elétrons.\n";
    } else {
        currentAtom->removeElectrons(e);
        std::cout << "\nRemovidos " << e << " elétrons.\n";
    }
    
    std::cout << currentAtom->toDetailedString() << std::endl;
    pressAnyKey();
}

void SimulationUI::showVariationsMenu() {
    if (!currentAtom) {
        std::cout << "Nenhum elemento carregado!\n";
        pressAnyKey();
        return;
    }
    
    showVariations();
}

void SimulationUI::run() {
    int choice;
    
    do {
        clearScreen();
        std::cout << "=== SIMULADOR ATOMICO ===\n\n";
        std::cout << "1. Carregar elemento da tabela periódica\n";
        std::cout << "2. Mostrar tabela periódica\n";
        std::cout << "3. Criar novo átomo\n";
        std::cout << "4. Modificar nêutrons\n";
        std::cout << "5. Modificar elétrons\n";
        std::cout << "6. Mostrar variações de átomo\n";
        std::cout << "7. Sair\n";
        std::cout << "\nEscolha: ";
        choice = getMenuChoice(1, 7);
        
        switch (choice) {
            case 1:
                loadElement();
                break;
            case 2:
                showPeriodicTable();
                pressAnyKey();
                break;
            case 3:
                addNewAtom();
                break;
            case 4:
                modifyNeutrons();
                break;
            case 5:
                modifyElectrons();
                break;
            case 6:
                showVariations();
                break;
            case 7:
                std::cout << "Saindo da simulação...\n";
                break;
        }
    } while (choice != 7);
}