#include "VisualSimulation.h"
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>

// ============ CONSTRUTOR ATOM VISUAL ============

AtomVisual::AtomVisual()
    : position(0, 0), velocity(0, 0), protons(0), neutrons(0), electrons(0),
      radius(20.0f), isSelected(false) {}

// Atualizar visual a partir do átomo
void AtomVisual::updateFromAtom(const Atom& atom, const PeriodicTable& table) {
    protons = atom.getProtons();
    neutrons = atom.getNeutrons();
    electrons = atom.getElectrons();
    
    // Obter símbolo e nome da tabela periódica
    Nuclide nuclide = table.getElement(protons);
    if (nuclide.atomicNumber > 0) {
        symbol = nuclide.symbol;
        elementName = nuclide.name;
    } else {
        symbol = "X";
        elementName = "Elemento " + std::to_string(protons);
    }
    
    // Calcular cor baseada no elemento
    // Cores diferentes para grupos da tabela periódica
    elementColor = getElementColor(protons);
    
    // Calcular raio baseado no número de massa
    massNumber = protons + neutrons;
    radius = 20.0f + (massNumber * 2.0f);
    
    // Posição baseada no índice (para múltiplos átomos)
    // Para um único átomo, centralizar
    position = Vector2{ 400, 300 };
    
    // Calcular carga
    int charge = protons - electrons;
    
    // Atualizar isSelected baseado se tem variações instáveis
    if (atom.getStability() < 0.5) {
        isSelected = true;
    } else {
        isSelected = false;
    }
}

Color AtomVisual::getElementColor(int atomicNumber) {
    // Paleta de cores para elementos conhecidos
    static const std::map<int, Color> elementColors = {
        {1,  RED},       // Hidrogênio
        {2,  ORANGE},    // Hélio
        {3,  YELLOW},    // Lítio
        {4,  DARKGRAY},  // Bério
        {5,  GOLD},      // Boro
        {6,  LIGHTGRAY}, // Carbono
        {7,  DARKGRAY},  // Nitrogênio
        {8,  PURPLE},    // Oxigênio
        {9,  MAROON},    // Fluor
        {10, DARKBLUE},  // Neônio
        {11, SKYBLUE},   // Sódio
        {12, LIME},      // Magnésio
        {13, VIOLET},    // Alumínio
        {14, DARKGRAY},  // Silício
        {15, BROWN},     // Fósforo
        {16, ORANGE},    // Enxofre
        {17, PINK},      // Cloro
        {18, BLUE},      // Argônio
        {19, MAROON},    // Potássio
        {20, GOLD},      // Cálcio
        {26, DARKBROWN}, // Ferro
        {29, BROWN},     // Cobre
        {47, GOLD},      // Prata
        {79, GOLD},      // Ouro
        {82, SILVER},    // Chumbo
        {92, DARKGRAY}   // Urânio
    };
    
    auto it = elementColors.find(atomicNumber);
    if (it != elementColors.end()) {
        return it->second;
    }
    return LIGHTGRAY; // Cor padrão
}

void AtomVisual::draw() const {
    // Desenhar orbitais simulados (círculos concêntricos)
    int orbitalLayers = 3;
    
    // Desenhar camadas de nêutrons/ elétrons
    for (int i = 1; i <= orbitalLayers; i++) {
        float layerRadius = radius / (orbitalLayers + 1) * i;
        Color layerColor = elementColor;
        layerColor.a = 100; // Semi-transparente
        DrawCircleV(position, layerRadius, layerColor);
    }
    
    // Desenhar núcleo
    Color nucleusColor = WHITE;
    if (electrons == protons) {
        nucleusColor = GREEN;  // Estável - carga neutra
    } else {
        nucleusColor = RED;    // Íon - carga desbalanceada
    }
    
    DrawCircleV(position, radius * 0.3f, nucleusColor);
    
    // Desenhar símbolo do elemento
    DrawText(symbol.c_str(), 
             (int)(position.x - (symbol.length() * 4)), 
             (int)(position.y - 12), 
             12, WHITE);
    
    // Desenhar número atômico
    std::string anText = "Z:" + std::to_string(protons);
    DrawText(anText.c_str(),
             (int)(position.x - 30),
             (int)(position.y + 20),
             10, LIGHTGRAY);
    
    // Desenhar número de massa
    std::string massText = "A:" + std::to_string(protons + neutrons);
    DrawText(massText.c_str(),
             (int)(position.x + 10),
             (int)(position.y + 20),
             10, LIGHTGRAY);
    
    // Desenhar elétrons visíveis
    int visibleElectrons = std::min(electrons, 2);
    for (int i = 0; i < visibleElectrons; i++) {
        float electronRadius = 6.0f;
        float angle = (i * 6.28f / 2) + GetTime() * 50.0f; // Animação suave
        float electronX = position.x + (radius - 15) * cosf(angle * DEG2RAD);
        float electronY = position.y + (radius - 15) * sinf(angle * DEG2RAD);
        DrawCircleV(Vector2{(float)electronX, (float)electronY}, electronRadius, BLUE);
    }
    
    // Se selecionado, mostrar informações
    if (isSelected) {
        DrawRectangleV(position + Vector2{ -60, -80 }, Vector2{ 120, 60 }, Fade(GRAY, 0.8f));
        std::string info = "Carga: " + std::to_string(protons - electrons) + "e";
        DrawText(info.c_str(), (int)(position.x - 50), (int)(position.y - 70), 10, BLACK);
    }
}

// ============ CONSTRUTOR VISUAL SIMULATION ============

VisualSimulation::VisualSimulation()
    : currentElement(1), selectedAtomIndex(-1), showTable(true), showInfo(true),
      mode(VIEW), selectedAtomicNumber(1) {
    mode = VIEW;
}

// ============ INIT ============

void VisualSimulation::init(int screenWidth, int screenHeight) {
    // Inicializar tabela periódica (já feita no construtor de PeriodicTable)
    
    // Configurar retângulos da interface
    int tableWidth = 800;
    int tableHeight = 500;
    
    tableRect = Rectangle{ 
        (screenWidth - tableWidth) / 2, 
        20, 
        tableWidth, 
        tableHeight 
    };
    
    addButton = Rectangle{ 
        (screenWidth - 150) / 2, 
        tableHeight + 40, 
        150, 
        30 
    };
    
    variationsButton = Rectangle{ 
        (screenWidth + 50) / 2, 
        tableHeight + 40, 
        150, 
        30 
    };
    
    neutronsButton = Rectangle{ 
        (screenWidth - 150) / 2, 
        tableHeight + 90, 
        150, 
        30 
    };
    
    electronsButton = Rectangle{ 
        (screenWidth + 50) / 2, 
        tableHeight + 90, 
        150, 
        30 
    };
    
    // Posicionar átomo inicial
    if (atoms.empty()) {
        addAtomFromPeriodic(currentElement);
    }
}

// ============ LOOP PRINCIPAL ============

void VisualSimulation::run() {
    int screenWidth = 1200;
    int screenHeight = 800;
    
    InitWindow(screenWidth, screenHeight, "Simulacao Atomic Visual - C++ Raylib");
    SetTargetFPS(60);
    
    init(screenWidth, screenHeight);
    
    // Evento de resize (simplificado)
    while (!WindowShouldClose()) {
        handleInput();
        update();
        render();
    }
    
    CloseWindow();
}

// ============ INPUT HANDLER ============

void VisualSimulation::handleInput() {
    // Input de texto (se ativo)
    if (inputActive) {
        int key = GetKeyPressed();
        while (key > 0) {
            if (key >= 32 && key <= 125 && inputBuffer.length() < 20) {
                inputBuffer += (char)key;
            }
            key = GetKeyPressed();
        }
        
        if (IsKeyBackspace()) {
            if (!inputBuffer.empty()) {
                inputBuffer.pop_back();
            }
        }
        
        if (IsKeyEnter()) {
            // Processar input
            try {
                selectedAtomicNumber = std::stoi(inputBuffer);
                if (selectedAtomicNumber < 1) selectedAtomicNumber = 1;
                if (selectedAtomicNumber > 118) selectedAtomicNumber = 118;
                inputActive = false;
                addAtomFromPeriodic(selectedAtomicNumber);
            } catch (...) {
                // Ignorar erros de conversão
            }
            inputActive = false;
        }
        
        if (IsKeyEscape()) {
            inputActive = false;
        }
        return;
    }
    
    // Verificar cliques e teclas
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mousePos = GetMousePosition();
        
        // Verificar clique na tabela periódica
        if (CheckCollisionPointRec(mousePos, tableRect)) {
            // Calcular qual elemento foi clicado baseando-se na posição
            // Simplificado: mostrar tabela completa
        }
        
        // Verificar botão Adicionar
        if (CheckCollisionPointRec(mousePos, addButton)) {
            inputActive = true;
            inputBuffer = std::to_string(currentElement);
            return;
        }
        
        // Verificar botão Variações
        if (CheckCollisionPointRec(mousePos, variationsButton)) {
            if (selectedAtomIndex >= 0 && selectedAtomIndex < (int)atoms.size()) {
                generateAtomVariations(selectedAtomIndex);
            }
        }
        
        // Verificar botão Nêutrons
        if (CheckCollisionPointRec(mousePos, neutronsButton)) {
            if (selectedAtomIndex >= 0 && selectedAtomIndex < (int)atoms.size()) {
                modifyNeutrons(selectedAtomIndex, -1); // Remover 1 nêutron por clique
            }
        }
        
        // Verificar botão Elétrons
        if (CheckCollisionPointRec(mousePos, electronsButton)) {
            if (selectedAtomIndex >= 0 && selectedAtomIndex < (int)atoms.size()) {
                modifyElectrons(selectedAtomIndex, -1); // Remover 1 elétron por clique
            }
        }
        
        // Verificar clique em átomo para selecionar
        for (int i = 0; i < (int)atoms.size(); i++) {
            float dx = mousePos.x - atoms[i].position.x;
            float dy = mousePos.y - atoms[i].position.y;
            float dist = sqrt(dx * dx + dy * dy);
            if (dist < atoms[i].radius) {
                selectedAtomIndex = i;
                showInfo = true;
                break;
            }
        }
    }
    
    // Teclas de atalho
    if (IsKeyPressed(KEY_ONE)) currentElement = 1;
    if (IsKeyPressed(KEY_TWO)) currentElement = 2;
    if (IsKeyPressed(KEY_THREE)) currentElement = 3;
    if (IsKeyPressed(KEY_FOUR)) currentElement = 4;
    if (IsKeyPressed(KEY_FIVE)) currentElement = 5;
    if (IsKeyPressed(KEY_SIX)) currentElement = 6;
    if (IsKeyPressed(KEY_SEVEN)) currentElement = 7;
    if (IsKeyPressed(KEY_EIGHT)) currentElement = 8;
    if (IsKeyPressed(KEY_NINE)) currentElement = 9;
    if (IsKeyPressed(KEY_ZERO)) currentElement = 10;
    
    // Teclas para modificar átomo selecionado
    if (selectedAtomIndex >= 0 && selectedAtomIndex < (int)atoms.size()) {
        if (IsKeyPressed(KEY_UP)) {
            modifyElectrons(selectedAtomIndex, 1); // Adicionar elétron
        }
        if (IsKeyPressed(KEY_DOWN)) {
            modifyElectrons(selectedAtomIndex, -1); // Remover elétron
        }
        if (IsKeyPressed(KEY_LEFT)) {
            modifyNeutrons(selectedAtomIndex, -1); // Remover nêutron
        }
        if (IsKeyPressed(KEY_RIGHT)) {
            modifyNeutrons(selectedAtomIndex, 1); // Adicionar nêutron
        }
    }
}

// ============ UPDATE ============

void VisualSimulation::update() {
    // Atualizar animações
    for (auto& atom : atoms) {
        // Pequena animação de pulso quando instável
        if (atom.isSelected) {
            atom.position.x += sinf(GetTime() * 2.0f) * 0.5f;
            atom.position.y += cosf(GetTime() * 1.5f) * 0.3f;
        }
    }
    
    // Lógica de história - salvar estado anterior
    if (!atoms.empty()) {
        history.push_back(atoms[selectedAtomIndex >= 0 ? selectedAtomIndex : 0]);
        if (history.size() > 50) {
            history.erase(history.begin()); // Manter apenas últimos 50 estados
        }
    }
}

// ============ RENDER ============

void VisualSimulation::render() {
    BeginDrawing();
    
    ClearBackground(BLACK);
    
    // Desenhar fundo com grade discreta
    for (int i = 0; i < 1200; i += 50) {
        for (int j = 0; j < 800; j += 50) {
            DrawRectangle(i, j, 25, 25, Fade(DARKGRAY, 0.1f));
        }
    }
    
    // Desenhar título
    DrawText("SIMULADOR ATOMICO VISUAL", 
             (GetScreenWidth() - 400) / 2, 
             20, 
             20, YELLOW);
    
    // Desenhar informações do topo
    drawHUD();
    
    // Desenhar tabela periódica visual
    drawPeriodicTable();
    
    // Desenhar átomos
    for (const auto& atom : atoms) {
        atom.draw();
    }
    
    // Painel de informações do átomo selecionado
    if (showInfo && !atoms.empty() && selectedAtomIndex >= 0 && selectedAtomIndex < (int)atoms.size()) {
        drawAtomInfoPanel();
    }
    
    // Interface do usuário
    // Botão Adicionar
    DrawRectanglePro(addButton, Vector2{ 0, 0 }, 0, 
                     mode == ADD ? GREEN : DARKGRAY);
    DrawText("ADICIONAR", (int)addButton.x + 10, (int)addButton.y + 8, 15, WHITE);
    
    // Botão Variações
    DrawRectanglePro(variationsButton, Vector2{ 0, 0 }, 0,
                     mode == VARIATIONS ? GREEN : DARKGRAY);
    DrawText("VARIAÇÕES", (int)variationsButton.x + 10, (int)variationsButton.y + 8, 15, WHITE);
    
    // Botão Nêutrons
    DrawRectanglePro(neutronsButton, Vector2{ 0, 0 }, 0,
                     mode == NEUTRONS ? GREEN : DARKGRAY);
    DrawText("NÊUTRONS", (int)neutronsButton.x + 10, (int)neutronsButton.y + 8, 15, WHITE);
    
    // Botão Elétrons
    DrawRectanglePro(electronsButton, Vector2{ 0, 0 }, 0,
                     mode == ELECTRONS ? GREEN : DARKGRAY);
    DrawText("ELETRÕES", (int)electronsButton.x + 10, (int)electronsButton.y + 8, 15, WHITE);
    
    // Instruções
    DrawText("1-10: Selecionar elemento | ARROWS: Modificar | CLICK: Selecionar átomo", 
             20, GetScreenHeight() - 40, 18, DARKGRAY);
    
    EndDrawing();
}

void VisualSimulation::drawHUD() const {
    // Painel lateral com informações
    std::string currentInfo = "Elemento Atual: " + std::string(1, 
        currentElement >= 1 && currentElement <= 118 ? 
        "H He Li Be B C N O F Ne Na Mg Al Si P S Cl Ar K Ca"[currentElement*2] : ' ');
    
    DrawText(currentInfo.c_str(), 20, GetScreenHeight() - 100, 18, DARKGRAY);
    
    // Mostrar status do átomo selecionado
    if (!atoms.empty()) {
        std::string status = "Atomos criados: " + std::to_string(atoms.size());
        DrawText(status.c_str(), 20, GetScreenHeight() - 70, 18, DARKGRAY);
        
        if (selectedAtomIndex >= 0 && selectedAtomIndex < (int)atoms.size()) {
            const AtomVisual& atom = atoms[selectedAtomIndex];
            std::string atomInfo = "Atom Selecionado: " + atom.symbol + " Z=" + 
                                   std::to_string(atom.protons) + 
                                   " N=" + std::to_string(atom.neutrons) + 
                                   " E=" + std::to_string(atom.electrons);
            DrawText(atomInfo.c_str(), 20, GetScreenHeight() - 40, 18, YELLOW);
        }
    }
}

void VisualSimulation::drawPeriodicTable() {
    // Simplificado: desenhar apenas retângulos representando elementos
    // Na implementação completa, teria os símbolos reais
    
    const int elementWidth = 35;
    const int elementHeight = 30;
    const int cols = 18; // Grupos da tabela periódica
    const int rows = 8;  // Linhas visíveis
    
    int startX = (GetScreenWidth() - (cols * elementWidth)) / 2;
    int startY = 100;
    
    // Elementos principais (H a Ca, Z=1 a Z=20)
    int elementZ[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                      11, 12, 13, 14, 15, 16, 17, 18, 19, 20};
    
    for (int i = 0; i < 20; i++) {
        int col = i % cols;
        int row = i / cols;
        
        int x = startX + col * elementWidth;
        int y = startY + row * elementHeight;
        
        Nuclide element = periodicTable.getElement(elementZ[i]);
        if (element.atomicNumber > 0) {
            Color colColor = getElementColor(elementZ[i]);
            
            // Se este elemento já tem um átomo, destacar
            bool hasAtom = false;
            for (const auto& a : atoms) {
                // Verificar aproximado (simplificado)
                if (a.protons == elementZ[i]) {
                    hasAtom = true;
                    break;
                }
            }
            
            // Desenhar retângulo do elemento
            DrawRectangle(x, y, elementWidth, elementHeight, colColor);
            
            // Símbolo
            std::string symbol = element.symbol;
            int fontSize = 12;
            int textWidth = MeasureText(symbol.c_str(), fontSize);
            DrawText(symbol.c_str(), 
                     x + (elementWidth - textWidth) / 2, 
                     y + 5, 
                     fontSize, WHITE);
            
            // Número atômico
            std::string zText = "Z" + std::to_string(elementZ[i]);
            int zWidth = MeasureText(zText.c_str(), 10);
            DrawText(zText.c_str(),
                     x + (elementWidth - zWidth) / 2,
                     y + elementHeight - 20,
                     10, WHITE);
            
            // Se tem átomo desta elemento, desenhar ponto
            if (hasAtom) {
                DrawCircle(x + elementWidth / 2, y + elementHeight / 2, 8, GREEN);
            }
        }
    }
}

void VisualSimulation::drawAtomInfoPanel() const {
    if (atoms.empty() || selectedAtomIndex < 0 || selectedAtomIndex >= (int)atoms.size()) return;
    
    const AtomVisual& atom = atoms[selectedAtomIndex];
    
    // Painel retangular
    Rect panelRect = { 20, 20, 300, 200 };
    DrawRectangleRounded(panelRect, 0.3f, 6, Fade(BLACK, 0.8f));
    DrawRectangleLinesEx(panelRect, 2, YELLOW);
    
    // Título
    DrawText("INFORMACOES DO ATOMO", 30, 30, 18, YELLOW);
    
    // Informações
    std::string infoLines[] = {
        "Símbolo: " + atom.symbol,
        "Nome: " + atom.elementName,
        "Prótons: " + std::to_string(atom.protons),
        "Nêutrons: " + std::to_string(atom.neutrons),
        "Elétrons: " + std::to_string(atom.electrons),
        "Carga: " + std::to_string(atom.protons - atom.electrons) + "e",
        "Número de Massa: " + std::to_string(atom.protons + atom.neutrons),
        "Estabilidade: " + std::to_string((int)(atom.stability * 100)) + "%"
    };
    
    for (int i = 0; i < 8; i++) {
        if (i < (int)sizeof(infoLines)/sizeof(infoLines[0])) {
            DrawText(infoLines[i].c_str(), 40, 60 + i * 25, 16, WHITE);
        }
    }
    
    // Barra de estabilidade
    float stabilityBarWidth = 200;
    float stabilityPercent = atom.stability * 100;
    
    DrawRectangle(50, 150, stabilityBarWidth, 20, Fade(DARKGRAY, 0.5f));
    DrawRectangle(50, 150, stabilityBarWidth * (stabilityPercent / 100.0f), 20, GREEN);
    
    DrawText(TextFormat("%.1f%%", stabilityPercent), 250, 150, 18, BLACK);
}

void VisualSimulation::addAtomFromPeriodic(int atomicNumber) {
    // Verificar se já existe átomo com este número atômico
    bool alreadyExists = false;
    for (const auto& atom : atoms) {
        if (atom.protons == atomicNumber) {
            alreadyExists = true;
            break;
        }
    }
    
    if (!alreadyExists) {
        Nuclide element = periodicTable.getElement(atomicNumber);
        if (element.atomicNumber > 0) {
            Atom newAtom(element.atomicNumber, element.neutrons, element.electrons,
                         element.symbol, element.name);
            AtomVisual visual;
            visual.updateFromAtom(newAtom, periodicTable);
            atoms.push_back(visual);
        }
    }
}

void VisualSimulation::modifyNeutrons(int index, int delta) {
    if (index >= 0 && index < (int)atoms.size()) {
        // Acessar o átomo correspondente - precisamos de referência não-const
        // Isso indica que precisamos refatorar um pouco
        if (atoms[index].neutrons + delta >= 0) {
            // Modificar através do Atom original
            // Por enquanto, atualizar visual diretamente
            atoms[index].neutrons += delta;
            atoms[index].updateFromAtom(Atom(atoms[index].protons, atoms[index].neutrons, atoms[index].electrons), periodicTable);
        }
    }
}

void VisualSimulation::modifyElectrons(int index, int delta) {
    if (index >= 0 && index < (int)atoms.size()) {
        if (atoms[index].electrons + delta >= 0) {
            atoms[index].electrons += delta;
            // Recriar visual atualizado
            Nuclide nuclide = periodicTable.getElement(atoms[index].protons);
            Atom tempAtom(nuclide.atomicNumber, nuclide.neutrons, atoms[index].electrons,
                          nuclide.symbol, nuclide.name);
            atoms[index].updateFromAtom(tempAtom, periodicTable);
        }
    }
}

void VisualSimulation::generateAtomVariations(int index) {
    if (index < 0 || index >= (int)atoms.size()) return;
    
    // Criar uma visualização das variações
    // Por enquanto, apenas marcar o átomo selecionado para mostrar variações
    // Podemos adicionar átomos variantes ao vetor
    
    Nuclide base = periodicTable.getElement(atoms[index].protons);
    
    // Remover átomos variantes existentes para este elemento
    // (simplificado: vamos apenas adicionar algumas variações)
    
    // Adicionar variações com mais nêutrons
    for (int i = 1; i <= 3; i++) {
        if (atoms[index].neutrons + i >= 0) {
            AtomVisual varVisual;
            varVisual.protons = atoms[index].protons;
            varVisual.neutrons = atoms[index].neutrons + i;
            varVisual.electrons = atoms[index].electrons;
            varVisual.updateFromAtom(Atom(base.atomicNumber, base.neutrons + i, base.electrons), periodicTable);
            varVisual.position = atoms[index].position; // Mesma posição
            varVisual.radius = atoms[index].radius;
            varVisual.isSelected = false;
            atoms.push_back(varVisual);
        }
    }
    
    // Adicionar variações com mais elétrons
    for (int i = 1; i <= 2; i++) {
        if (atoms[index].electrons + i >= 0) {
            AtomVisual varVisual;
            varVisual.protons = atoms[index].protons;
            varVisual.neutrons = atoms[index].neutrons;
            varVisual.electrons = atoms[index].electrons + i;
            varVisual.updateFromAtom(Atom(base.atomicNumber, base.neutrons, base.electrons + i), periodicTable);
            varVisual.position = atoms[index].position;
            varVisual.radius = atoms[index].radius;
            varVisual.isSelected = false;
            atoms.push_back(varVisual);
        }
    }
}

void VisualSimulation::clearAtoms() {
    atoms.clear();
    history.clear();
}