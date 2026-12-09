# Black Hole Simulation with Gravitational Lensing

Uma simulação visual em C++ que demonstra os efeitos da gravidade sobre estrelas ao redor de um buraco negro, incluindo lente gravitacional (desviamento da luz previsto pela Relatividade Geral).

## Sobre a Simulação

Esta simulação cria um ambiente visualizado em OpenGL onde:

- **300 estrelas** são distribuídas esfericamente ao redor de um buraco negro central
- As estrelas orbitam o buraco negro utilizando física newtoniana (`v = sqrt(GM/r)`)
- **Lente gravitacional** faz a luz se curvar ao redor do buraco negro, desviando a posição aparente das estrelas próximas
- Um **disco de acreção** laranja-escarlate cerca o horizonte de eventos, com "pontos quentes" animados
- O **horizonte de eventos** aparece como um círculo negro central (ponto de não retorno)

### Efeitos Físicos Principais

1. **Gravidade Newtoniana**: Calculada via `F = GMm/r²` para determinar aceleração das estrelas
2. **Lente Gravitacional**: Desvio de luz proporcional a `mass/distance`, simulando como a luz se curva ao passar próximo a massa intensa
3. **Órbitas Estáveis**: Velocidades orbitais calculadas para manter as estrelas em órbitas circulares

## Estrutura do Projeto

```
black_hole_simulation/
├── CMakeLists.txt    # Configuração de build CMake
├── main.cpp          # Código-fonte da simulação
└── README.md         # Este arquivo
```

## Compilação e Execução

### Pré-requisitos

- CMake (versão 3.10 ou superior)
- Compilador C++ (GCC, Clang ou MSVC)
- OpenGL e GLFW 3

### Build no Windows (usando MinGW ou Visual Studio)

```bash
# 1. Criar diretório de build
mkdir build
cd build

# 2. Configurar com CMake
cmake ..

# 3. Compilar
make  # ou: cmake --build .

# 4. Executar
./black_hole_simulation
```

### No Linux

```bash
sudo apt-get install libglfw3-dev libgl1-mesa-dev cmake g++
mkdir build && cd build
cmake ..
make
./black_hole_simulation
```

### No macOS

```bash
brew install glfw cmake
mkdir build && cd build
cmake ..
make
./black_hole_simulation
```

## Controles

| Tecla | Função |
|-------|--------|
| **WASD** | Rotacionar câmera ao redor do buraco negro |
| **Setas Cima/Baixo** | Aproximar/afastar câmera (zoom) |
| **Espaço** | Mostrar/ocultar informações da simulação |
| **R** | Reiniciar simulação (gerar novas estrelas aleatórias) |
| **ESC** | Fechar a janela da simulação |

## Funcionalidades Técnicas

- **Renderização OpenGL 2D** com projeção ortográfica simples
- **Efeito de lente gravitacional** que desloca a posição aparente de estrelas próximas ao buraco negro
- **Disco de acreção** animado com pontos quentes que piscam
- **Controle de câmera** livre para visualizar o sistema de diferentes ângulos
- **Física newtoniana simplificada** para órbitas de estrelas
- **Aleatoriedade** na posição e brilho inicial das estrelas

## Física da Simulação

A simulação usa aproximações para efeitos visuais convincentes:

- **Velocidade orbital**: `v = sqrt(GM/r)` - estrelas mais próximas do buraco se movem mais rápido
- **Aceleração gravitacional**: `a = GM/r²` direcionada ao centro do buraco negro
- **Lente gravitacional**: ângulo de desvio `θ ≈ mass/distance` - quanto mais próximo, maior o desvio
- **Fricção dinâmica**: perda gradual de energia para evitar que estrelas escapem indefinitely

## Personalização

Para modificar a simulação:

- **Número de estrelas**: altere `initStars(300)` no `main()`
- **Força da gravidade**: ajuste a constante `G` e `BLACK_HOLE_MASS`
- **Velocidade orbital**: modifique o cálculo no `initStars()`
- **Efeito de lente**: altere o multiplicador `0.3f` em `applyGravitationalLensing()`
- **Visual do disco**: ajuste cores e raios em `renderBlackHole()`