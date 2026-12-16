# 🦋 Lorenz Chaos — Simulação do Efeito Borboleta em C++

Uma simulação visual do **Atrator de Lorenz**, desenvolvida em C++ com OpenCV, que demonstra como pequenas diferenças nas condições iniciais podem gerar resultados completamente diferentes em sistemas caóticos.

## 🔬 Sobre o projeto

O projeto simula duas trajetórias de um sistema dinâmico caótico, utilizando o modelo matemático de Lorenz e o método numérico **Runge-Kutta de 4ª ordem (RK4)**.

As trajetórias começam em condições praticamente idênticas, com uma diferença inicial muito pequena. Conforme o tempo passa, essa diferença pode aumentar significativamente.

Esse comportamento representa o chamado **Efeito Borboleta**, um conceito associado à Teoria do Caos.

A simulação apresenta:
- Duas trajetórias em tempo real.
- Visualização tridimensional do Atrator de Lorenz.
- Gráfico da divergência entre as trajetórias.
- Informações numéricas sobre a evolução do sistema.
- Controles interativos de câmera e simulação.

## 🛠️ Tecnologias utilizadas

- **C++17** — linguagem de programação.
- **OpenCV 5** — renderização gráfica e visualização.
- **CMake** — configuração e gerenciamento da compilação.
- **MSYS2 UCRT64 / MinGW-w64** — ambiente de desenvolvimento e compilador.

## 📋 Pré-requisitos

Este projeto foi configurado para Windows utilizando MSYS2 UCRT64.

Instale os seguintes pacotes pelo terminal UCRT64:

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc \
mingw-w64-ucrt-x86_64-cmake \
mingw-w64-ucrt-x86_64-make \
mingw-w64-ucrt-x86_64-opencv \
mingw-w64-ucrt-x86_64-pkgconf \
mingw-w64-ucrt-x86_64-qt6-base
```

**Importante:** o Qt6 é necessário para o backend gráfico utilizado pelo OpenCV neste ambiente.

## 🚀 Como executar

### 1. Clone o repositório

```bash
git https://github.com/arvres/Simulacoes-Cpp
```

Entre na pasta:

```bash
cd LorenzChaos
```

### 2. Configure o projeto

```bash
cmake -S . -B build -G "MinGW Makefiles" -DOpenCV_DIR=C:/msys64/ucrt64/lib/cmake/opencv5
```

### 3. Compile

```bash
cmake --build build -j4
```

### 4. Execute

```bash
./build/lorenz.exe
```

Após a execução, uma janela será aberta com a simulação gráfica do Atrator de Lorenz.

## 🎮 Controles

| Tecla | Função |
|---|---|
| W | Mover a visualização para cima |
| A | Mover para a esquerda |
| S | Mover para baixo |
| D | Mover para a direita |
| + / - / scroll do mouse | Aproximar ou afastar (zoom) |
| R | Reiniciar a simulação |
| Espaço | Ativar/desativar rotação automática |
| ESC | Encerrar a simulação |

## 🧰 Troubleshooting — Solução de problemas

### 1. O programa executa, mas nenhuma janela aparece

Verifique se as dependências gráficas do OpenCV estão instaladas.

No MSYS2 UCRT64, execute:

```bash
pacman -S mingw-w64-ucrt-x86_64-qt6-base
```

Depois, tente executar novamente:

```bash
./build/lorenz.exe
```

### 2. Erro relacionado a DLLs do OpenCV ou Qt6

Verifique se o terminal está utilizando o ambiente correto:

```bash
echo $MSYSTEM
```

O resultado esperado é:

```text
UCRT64
```

Confira também se o diretório de bibliotecas está no PATH:

```bash
echo $PATH
```

Deve incluir:

```text
/ucrt64/bin
```

Se necessário:

```bash
export PATH="/ucrt64/bin:$PATH"
```

### 3. Erro ao encontrar o OpenCV durante a configuração do CMake

Confira se o pacote está instalado:

```bash
pacman -Q mingw-w64-ucrt-x86_64-opencv
```

Se estiver instalado, configure novamente:

```bash
cmake -S . -B build -G "MinGW Makefiles" -DOpenCV_DIR=C:/msys64/ucrt64/lib/cmake/opencv5
```

### 4. Alterações no código não aparecem na simulação

Recompile o projeto:

```bash
cmake --build build -j4
```

Depois execute novamente:

```bash
./build/lorenz.exe
```

### 5. Verificar dependências do executável

Para identificar bibliotecas que não estão sendo encontradas:

```bash
cygcheck ./build/lorenz.exe
```

## 📁 Estrutura do projeto

```text
LorenzChaos/
│
├── CMakeLists.txt
├── lorenz.cpp
├── README.md
│
└── build/
    └── lorenz.exe
```

## 📚 Conceito científico

O Atrator de Lorenz é um exemplo clássico de sistema dinâmico caótico. Ele demonstra que sistemas determinísticos podem apresentar comportamento extremamente sensível às condições iniciais.

A simulação ilustra visualmente como duas trajetórias inicialmente próximas podem se afastar ao longo do tempo, tornando difícil prever seu comportamento futuro a longo prazo.

**Pequenas mudanças podem gerar grandes consequências.**
