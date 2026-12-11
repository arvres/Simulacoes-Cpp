# 🧪 Simulação Atômica em C++

Projeto de simulação de átomos com interface terminal e gráfica (Raylib).

## 📁 Estrutura do Projeto

```
AtomicSimulation/
├── AtomicSimulation.exe         ← Versão terminal (já compilado)
├── AtomicSimulation_Terminal.exe ← Versão terminal alternativa
├── include/
│   ├── AtomicStructure.h        → Lógica de átomos e tabela periódica
│   ├── SimulationUI.h           → Interface do terminal
│   └── VisualSimulation.h       → Interface gráfica Raylib
├── src/
│   ├── AtomicStructure.cpp      → Implementação estrutural
│   ├── SimulationUI.cpp         → Implementação terminal
│   └── VisualSimulation.cpp     → Implementação gráfica
└── README.md                    → Este arquivo
```

## ▶️ Como Executar

### 🔹 Versão Terminal (Recomendada - já funciona!)

**Execute diretamente:**
```
AtomicSimulation_Terminal.exe
```

**Ou compile do fonte:**
```bash
g++ -std=c++17 -IC:\Users\arvre\OneDrive\Desktop\testesAvancados\AtomicSimulation\include ^
  C:\Users\arvre\OneDrive\Desktop\testesAvancados\AtomicSimulation\src\main.cpp ^
  C:\Users\arvre\OneDrive\Desktop\testesAvancados\AtomicSimulation\src\AtomicStructure.cpp ^
  C:\Users\arvre\OneDrive\Desktop\testesAvancados\AtomicSimulation\src\SimulationUI.cpp ^
  -o AtomicSimulation_Terminal.exe
```

### 🔹 Versão Gráfica (Interface visual em tempo real)

**Requer biblioteca Raylib.** Para rodar:

#### 1. Instalar Raylib no Windows

**Opção A - Usando vcpkg (recomendado):**
```powershell
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg install raylib:x64-windows
```

**Opção B - Download Manual:**
1. Baixe em: https://sourceforge.net/projects/raylib.mirror/files/5.5/raylib-5.5_win64_mingw-w64.zip/download
2. Extraia para `C:\raylib\`
3. Ou coloque o `raylib.dll` na mesma pasta do executável

#### 2. Compilar a versão gráfica:

```bash
g++ -std=c++17 -IC:\Users\arvre\OneDrive\Desktop\testesAvancados\AtomicSimulation\include ^
  C:\Users\arvre\OneDrive\Desktop\testesAvancados\AtomicSimulation\src\main.cpp ^
  C:\Users\arvre\OneDrive\Desktop\testesAvancados\AtomicSimulation\src\VisualSimulation.cpp ^
  -o AtomicSimulation_Visual.exe ^
  -L"C:\raylib\lib" -lraylib -lopengl32 -lgdi32 -lwinmm
```

#### 3. Executar:

```bash
AtomicSimulation_Visual.exe
```

## ⌨️ Controles

### 🔹 Versão Terminal

| Tecla | Função |
|-------|--------|
| `1-10` | Selecionar elemento (H a Ne) |
| `← →`  | Adicionar/remover nêutrons |
| `↑ ↓`  | Adicionar/remover elétrons |
| `ESC`  | Limpar seleção |
| `Enter` | Confirmar input de elemento |

### 🔹 Versão Gráfica (Raylib)

| Controle | Função |
|----------|--------|
| `CLIQUE` em átomo | Selecionar para ver detalhes |
| `Setas directionais` | Modificar nêutrons/élétrons |
| `1-10` | Selecionar elemento da tabela periódica |
| `Botão "Var." | Mostrar variações do átomo |
| `Botão "ADICIONAR"` | Adicionar novo átomo |

## 🎯 Funcionalidades

### Lógica Atômica (ambas as versões):
- ✅ Tabela periódica completa (118 elementos)
- ✅ Adicionar novos átomos pela tabela periódica
- ✅ Modificar número de nêutrons e elétrons
- ✅ Calcular variações e estabilidade atômica
- ✅ Mostrar carga do átomo (prótons - elétrons)
- ✅ Gerar variações com diferentes combinações

### Interface Gráfica (somente Raylib):
- ✅ Átomos renderizados com núcleo e orbitais
- ✅ Animação de elétrons em tempo real
- ✅ Cores diferentes para cada elemento
- ✅ Painel de informações ao clicar
- ✅ Barra de estabilidade visual
- ✅ Histórico de alterações

## 📚 Detalhes Técnicos

- **Linguagem**: C++17
- **Estrutura**: Classes `Atom`, `Nuclide`, `PeriodicTable`, `SimulationUI`
- **Dados**: Tabela periódica com 118 elementos químicos
- **Variações**: Geração automática de isótopos e íons
- **Estabilidade**: Cálculo baseado na razão nêutrons/prótons

## 🛠️ Solução de Problemas

### Se der erro "raylib.h not found":
1. Instale a Raylib (vcpkg ou download manual)
2. Certifique-se que o `raylib.h` está na pasta `include/`
3. Adicione `-IC:\raylib\include` ao comando g++
4. Adicione `-L C:\raylib\lib -lraylib` ao linker

### Se o executável não rodar:
1. Verifique se está na pasta correta
2. Execute pelo Prompt de Comando (cmd)
3. Certifique-se das dependências Visual C++ Redistributable

## 📦 Para Compartilhar

Zipeie toda a pasta `AtomicSimulation/` ou submeta ao Git:
```bash
cd C:\Users\arvre\OneDrive\Desktop\testesAvancados\AtomicSimulation
git init
git add .
git commit -m "Versão 1.0 - Simulação atômica C++ com interfaces terminal e gráfica"
```