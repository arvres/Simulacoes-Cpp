# Atomic Lab

Simulador interativo de átomos em **C++17** desenvolvido como um laboratório virtual de física e química. Permite construir, modificar e analisar átomos em tempo real, observando como alterações no número de prótons, nêutrons e elétrons afetam a identidade química, a carga elétrica, a formação de isótopos/íons e a estabilidade nuclear.

## Principais Funcionalidades

* **Visualização 3D em Tempo Real**: Núcleo com prótons (vermelho) e nêutrons (azul) empacotados e elétrons (ciano) animados em órbitas 3D, com controles de rotação, pan, zoom e presets de escala (*modelo visual simplificado*).

* **Tabela Periódica Interativa**: Catálogo completo dos **118 elementos químicos**, com busca por nome, símbolo ou número atômico ($Z$), filtro por família química e carregamento instantâneo da estrutura atômica.

* **Manipulação de Partículas e Histórico**: Controles individuais para adicionar/remover prótons, nêutrons e elétrons, com **Desfazer (Undo)**, **Refazer (Redo)**, comparação antes/depois e reinício do experimento.

* **Análise Inteligente de Variações**: Identificação automática de transmutação de elementos, isótopos (com dados de estabilidade nuclear e meia-vida quando catalogados), cátions e ânions, além do cálculo em tempo real de $Z$, $A$, carga elétrica e distribuição eletrônica.

## Tecnologias Utilizadas

* **C++17** (núcleo científico 100% desacoplado da interface gráfica)

* **OpenGL 3.3 Core** + **GLAD** + **GLM** (renderização 3D e matemática vetorial)

* **GLFW 3.4** (gerenciamento de janela e eventos)

* **Dear ImGui (Docking)** (interface científica e HUD)

* **CMake 3.20+** (gerenciamento de build e download automático das dependências via `FetchContent`)

## Estrutura do Projeto

```text
atomic_lab/
├── CMakeLists.txt                       # Build completo (Desktop OpenGL/ImGui + Testes)
├── Makefile                             # Build rápido e testes do núcleo científico (C++17)
├── README.md                            # Documentação e guia de instalação
├── include/
│   └── atomic_lab/
│       ├── core/                        # Núcleo científico independente da interface gráfica
│       │   ├── AtomState.hpp
│       │   ├── ChemicalElement.hpp
│       │   ├── ElementDatabase.hpp
│       │   ├── ExperimentHistory.hpp
│       │   ├── IsotopeDatabase.hpp
│       │   └── VariationAnalyzer.hpp
│       ├── render/                      # Motor de renderização 3D OpenGL
│       │   ├── AtomRenderer.hpp
│       │   ├── AtomSimulationView.hpp
│       │   ├── Camera3D.hpp
│       │   └── Shader.hpp
│       └── ui/                          # Interface científica em Dear ImGui
│           ├── ControlPanel.hpp
│           ├── HistoryPanel.hpp
│           ├── HudOverlay.hpp
│           ├── PeriodicTablePanel.hpp
│           ├── ScientificInfoPanel.hpp
│           └── Theme.hpp
├── src/
│   ├── main.cpp                         # Loop principal da aplicação desktop
│   ├── core/                            # Implementação da lógica científica e bancos de dados
│   │   ├── AtomState.cpp
│   │   ├── ChemicalElement.cpp
│   │   ├── ElementDatabase.cpp
│   │   ├── ExperimentHistory.cpp
│   │   ├── IsotopeDatabase.cpp
│   │   └── VariationAnalyzer.cpp
│   ├── render/                          # Implementação de câmera, shaders e geometria 3D
│   │   ├── AtomRenderer.cpp
│   │   ├── AtomSimulationView.cpp
│   │   ├── Camera3D.cpp
│   │   └── Shader.cpp
│   └── ui/                              # Implementação dos painéis e tema escuro científico
│       ├── ControlPanel.cpp
│       ├── HistoryPanel.cpp
│       ├── HudOverlay.cpp
│       ├── PeriodicTablePanel.cpp
│       ├── ScientificInfoPanel.cpp
│       └── Theme.cpp
└── tests/
    └── test_atomic_lab.cpp              # Suíte de testes automatizados do núcleo
```

## Guia de Instalação e Compilação

### Pré-requisitos

* Compilador compatível com **C++17** (GCC 9+, Clang 10+ ou MSVC 2019+)

* **CMake 3.20** ou superior

* **Git** (usado pelo CMake para baixar GLFW, GLM, GLAD e Dear ImGui)

* Drivers com suporte a **OpenGL 3.3**

#### Dependências adicionais no Linux (Ubuntu / Debian)

```bash
sudo apt update
sudo apt install -y build-essential cmake git libgl1-mesa-dev \
    libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev
```

#### Dependências adicionais no macOS

```bash
xcode-select --install
brew install cmake git
```

#### Dependências no Windows

* Instale o **Visual Studio 2022** (com o workload *Desenvolvimento para desktop com C++*) ou **MinGW-w64**

* Instale o **CMake** e o **Git** (disponíveis no `winget`):

```powershell
winget install Kitware.CMake Git.Git
```

### 1. Extrair ou clonar o projeto

```bash
git clone https://github.com/arvres/Simulacoes-Cpp
cd atomic_lab/
```

### 2. Compilar a aplicação completa (GUI + OpenGL 3D)

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

### 3. Executar o simulador

* **Linux / macOS**:

  ```bash
  ./build/atomic_lab
  ```

* **Windows (PowerShell / CMD)**:

  ```powershell
  .\build\Release\atomic_lab.exe
  ```

## Executar Testes do Núcleo Científico (Sem Interface Gráfica)

Caso queira validar apenas a lógica científica (banco dos 118 elementos, cálculos atômicos, detector de variações e histórico) sem compilar as dependências gráficas:

```bash
make test
```

Ou via CMake:

```bash
cmake -B build_core -DATOMIC_LAB_BUILD_APP=OFF
cmake --build build_core -j
ctest --test-dir build_core --output-on-failure
```

## Controles da Visualização 3D

* **Botão esquerdo + arrastar**: Rotacionar câmera ao redor do átomo

* **Botão direito + arrastar**: Mover câmera (pan)

* **Scroll do mouse**: Zoom

* **HUD inferior**: Alternar presets de escala (*Núcleo*, *Átomo*, *Órbitas*), pausar/retomar e ajustar velocidade orbital