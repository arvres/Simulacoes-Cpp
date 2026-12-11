#ifndef VISUAL_SIMULATION_H
#define VISUAL_SIMULATION_H

#include "AtomicStructure.h"
#include "raylib.h"
#include <vector>
#include <string>

// Estrutura para visualização de um átomo na tela
struct AtomVisual {
    Vector2 position;      // Posição na tela
    Vector2 velocity;      // Velocidade (opcional para animação)
    std::string symbol;
    int protons;
    int neutrons;
    int electrons;
    std::string elementName;
    Color elementColor;
    float radius;
    bool isSelected;
    
    AtomVisual();
    void updateFromAtom(const Atom& atom, const PeriodicTable& table);
    void draw() const;
};

// Interface de simulação visual
class VisualSimulation {
private:
    PeriodicTable periodicTable;
    std::vector<AtomVisual> atoms;
    std::vector<Atom> history;  // Histórico de mudanças
    int currentElement;         // Elemento selecionado da tabela periódica
    int selectedAtomIndex;      // Índice do átomo selecionado
    bool showTable;             // Mostrar/ocultar tabela periódica
    bool showInfo;              // Mostrar informações do átomo
    int mode;                   // Modo atual: VIEW, ADD, EDIT_NEUTRONS, EDIT_ELECTRONS
    
    // Controles de interface
    Rectangle tableRect;        // Retângulo da tabela periódica
    Rectangle addButton;        // Botão de adicionar
    Rectangle variationsButton; // Botão de variações
    Rectangle neutronsButton;   // Botão de nêutrons
    Rectangle electronsButton;  // Botão de elétrons
    
    // UI State
    int selectedAtomicNumber;   // Número atômico selecionado
    std::string inputBuffer;    // Buffer para input de texto
    bool inputActive;           // Se o input de texto está ativo
    
public:
    VisualSimulation();
    ~VisualSimulation();
    
    void init(int screenWidth, int screenHeight);
    void run();  // Loop principal
    
    // Métodos de eventos
    void handleInput();
    void update();
    void render();
    
    // Operações atômicas
    void addAtomFromPeriodic(int atomicNumber);
    void modifyNeutrons(int delta);
    void modifyElectrons(int delta);
    void generateAtomVariations(int index);
    void clearAtoms();
    
    // Getters
    const std::vector<AtomVisual>& getAtoms() const { return atoms; }
    const PeriodicTable& getPeriodicTable() const { return periodicTable; }
    
    // Desenho da tabela periódica visual
    void drawPeriodicTable();
    void drawAtomInfoPanel() const;
    void drawHUD() const;
};

#endif // VISUAL_SIMULATION_H