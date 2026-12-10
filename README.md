# Black Hole Simulation — Relatividade Geral & Lente Gravitacional (C++17 / OpenGL)

Simulação física e visual interativa em **C++17** e **OpenGL / GLFW** que modela a dinâmica orbital relativística de um aglomerado estelar ao redor de um **Buraco Negro de Kerr (em rotação)**. O projeto combina integração numérica simplética de segunda ordem com efeitos astrofísicos reais como lente gravitacional (Anel de Einstein), arrasto de referencial (*frame-dragging* de Lense-Thirring), precessão pós-newtoniana e disco de acreção com *Doppler beaming*.

---

## Principais Recursos e Modelagem Física

* **Métrica de Kerr e Horizonte de Eventos Dinâmico:** Calcula o raio de Schwarzschild ($R_s = \frac{2GM}{c^2}$) e o horizonte de eventos externo de um buraco negro em rotação ($r_+ = \frac{R_s}{2}\left(1 + \sqrt{1 - a^{*2}}\right)$), ajustáveis em tempo real.
* **Potencial Pseudo-Newtoniano de Paczynski–Wiita:** Reproduz a localização da órbita circular estável mais interna (ISCO) da Relatividade Geral sem o custo computacional de integração geodésica completa em 4D.
* **Precessão Pós-Newtoniana (1PN) & Efeito Lense–Thirring:** Modela o avanço do periastro das órbitas excêntricas e o campo gravitomagnético gerado pelo momento angular $\vec{J}$ do buraco negro (*frame-dragging*).
* **Integrador Predictor–Corrector Velocity Verlet:** Sub-stepping adaptativo (4 sub-passos por frame) com etapa preditora de velocidade para preservar estabilidade orbital e conservação de energia mesmo sob forças dependentes da velocidade.
* **Lente Gravitacional de Einstein:** Desvia dinamicamente a posição aparente e aplica magnificação gravitacional às estrelas situadas atrás do buraco negro, formando arcos gravitacionais, Anéis de Einstein e assimetria de rotação de Kerr.
* **Disco de Acreção Relativístico:** Renderização dividida por profundidade (frente/trás do horizonte) com perfil radial de temperatura, turbulência espiral animada e *relativistic Doppler beaming* (lado em aproximação mais brilhante).
* **HUD de Telemetria em Tempo Real:** Fonte vetorial bitmap 5×7 embutida diretamente no código (zero dependência de arquivos `.ttf` externos) exibindo massa, spin, raio do horizonte, estrelas absorvidas e FPS.

---

## Estrutura do Projeto

```text
testesAvancados/
├── .gitignore                        # Ignora pastas de build, binários e configurações locais
├── README.md                         # Documentação completa e guia de instalação
├── .vscode/
│   └── settings.json                 # Aponta o CMake Tools diretamente para black_hole_simulation/
└── black_hole_simulation/
    ├── CMakeLists.txt                # Build multiplataforma (Windows/Linux/macOS) com fallback GLFW 3.4
    ├── main.cpp                      # Motor físico, lente gravitacional, renderizador OpenGL e HUD
    └── README.md                     # Cópia da documentação na pasta do código-fonte
```

---

## Guia de Instalação e Compilação

### Pré-requisitos Gerais

* **Compilador C++17:** `g++` (GCC 8+), `clang++` ou MSVC (Visual Studio 2019+).
* **CMake:** versão **3.14** ou superior.
* **OpenGL:** drivers gráficos atualizados com suporte a OpenGL 2.1+.
* **GLFW 3.3+:** opcional no sistema — caso não esteja instalado, o `CMakeLists.txt` baixa e compila automaticamente o **GLFW 3.4** via `FetchContent` (sem exigir Git instalado).

---

### 1. Instalação no Windows

#### Opção A: MinGW-w64 + CMake (Recomendado)

1. **Instale as ferramentas (caso ainda não tenha):**
   * Via **MSYS2** (recomendado): abra o terminal *MSYS2 UCRT64* ou *MINGW64* e instale o toolchain:
     ```bash
     pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-glfw make
     ```
   * Ou utilize sua instalação existente do **MinGW-w64** e **CMake** adicionados à variável de ambiente `PATH` do Windows.

2. **Compile o projeto** no PowerShell, CMD ou Git Bash:
   ```bash
   cd black_hole_simulation
   mkdir build && cd build
   cmake ..
   cmake --build . -j
   ```
   > *Nota:* Se o `glfw` não estiver instalado no seu MinGW, o CMake baixará o pacote oficial do GLFW 3.4 automaticamente durante o comando `cmake ..`.

3. **Execute a simulação:**
   ```bash
   ./black_hole_simulation.exe
   ```
   *(O executável já é linkado estaticamente com `libgcc` e `libstdc++`, podendo ser aberto diretamente pelo Explorador de Arquivos sem erros de DLL).*

#### Opção B: Visual Studio (MSVC) ou VS Code (CMake Tools)

* **No VS Code:** Abra a pasta raiz `testesAvancados`. O arquivo `.vscode/settings.json` já configura `cmake.sourceDirectory` automaticamente. Selecione seu kit (`GCC / MinGW` ou `Visual Studio`) na barra inferior e clique em **Build / Run**.
* **Via terminal MSVC (Developer Command Prompt):**
  ```bat
  cd black_hole_simulation
  mkdir build && cd build
  cmake ..
  cmake --build . --config Release
  Release\black_hole_simulation.exe
  ```

---

### 2. Instalação no Linux

1. **Instale o compilador, CMake e bibliotecas de desenvolvimento OpenGL/GLFW:**

   * **Ubuntu / Debian / Linux Mint:**
     ```bash
     sudo apt update
     sudo apt install -y build-essential cmake libglfw3-dev libgl1-mesa-dev
     ```
   * **Fedora / RHEL:**
     ```bash
     sudo dnf install -y gcc-c++ cmake glfw-devel mesa-libGL-devel
     ```
   * **Arch Linux / Manjaro:**
     ```bash
     sudo pacman -S --needed base-devel cmake glfw mesa
     ```

   > *Nota sobre compilação automática do GLFW no Linux:* Caso você não instale `libglfw3-dev` e deixe o CMake compilar o GLFW 3.4 via `FetchContent`, certifique-se de ter os cabeçalhos X11/Wayland instalados (`sudo apt install libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libwayland-dev libxkbcommon-dev`).

2. **Compile e execute:**
   ```bash
   cd black_hole_simulation
   mkdir -p build && cd build
   cmake ..
   cmake --build . -j
   ./black_hole_simulation
   ```

---

### 3. Instalação no macOS

1. **Instale Xcode Command Line Tools e Homebrew:**
   ```bash
   xcode-select --install
   /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/brew.sh)"
   ```

2. **Instale dependências via Homebrew:**
   ```bash
   brew install cmake glfw
   brew install --cask xquartz  # Se precisar de X11
   ```

3. **Compile:**
   ```bash
   cd black_hole_simulation
   mkdir build && cd build
   cmake ..
   cmake --build . -j
   ./black_hole_simulation
   ```

---

## Controles Interativos

| Tecla / Entrada | Ação |
|:--|:--|
| **W / A / S / D** | Rotaciona a câmera orbitalmente (pitch e yaw) |
| **Mouse (Arrastar Botão Esq.)** | Rotação orbital livre com amortecimento suave |
| **Setas Cima / Baixo** | Aproxima ou afasta a câmera (Zoom In / Zoom Out) |
| **Scroll do Mouse** | Zoom suave |
| **Q / E** | Diminui / Aumenta a **Massa ($M$)** do buraco negro (`30.0` a `350.0`) |
| **Z / X** | Diminui / Aumenta o **Spin de Kerr ($a^*$)** (`0.00` a `0.998`) |
| **T** | Ativa / Oculta os rastros orbitais das estrelas |
| **P** | Pausa / Retoma a integração física |
| **Espaço** | Exibe / Oculta o painel HUD de telemetria |
| **R** | Restaura massa, spin, câmera e regenera o aglomerado estelar |
| **ESC** | Encerra a aplicação |

---

## Solução de Problemas (Troubleshooting)

* **`cmake: command not found` ou `g++: command not found` no Windows:** Verifique se as pastas `bin` do CMake e do MinGW-w64 estão incluídas na variável de ambiente `PATH` do sistema e reinicie o terminal.
* **Erro ao baixar GLFW via `FetchContent` (ambiente offline):** Instale o pacote `libglfw3-dev` (Linux) ou `mingw-w64-ucrt-x86_64-glfw` (MSYS2/Windows) para que o `find_package(glfw3 3.3)` utilize a biblioteca local sem acesso à internet.
* **Tela preta ou falha ao criar janela OpenGL:** Certifique-se de que os drivers de vídeo (NVIDIA, AMD ou Intel) estão atualizados e que você não está executando o binário em uma sessão SSH sem redirecionamento gráfico (`DISPLAY` / `WAYLAND_DISPLAY`).
* **Problemas no macOS com OpenGL:** O OpenGL clássico está depreciado em macOS 10.14+. Considere usar roteadores OpenGL via MoltenGL ou migrar para Metal (em desenvolvimento).

---

## Licença

Este projeto está sob licença MIT - sinta-se livre para usar, modificar e distribuir com atribuição.

---

## Créditos

* **Física:** Implementa equações da Relatividade Geral (métrica de Kerr, potencial de Paczynski-Wiita, efekto Lense-Thirring)
* **Renderização:** OpenGL 2.1 (compatibility profile) para máxima compatibilidade
* **Build System:** CMake com fallback automático para GLFW 3.4