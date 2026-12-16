cmake_minimum_required(VERSION 3.10)
project(LorenzChaos)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Encontra o OpenCV instalado no sistema
find_package(OpenCV REQUIRED)

add_executable(lorenz lorenz.cpp)

# Vincula os headers e bibliotecas do OpenCV ao executável
target_link_libraries(lorenz PRIVATE ${OpenCV_LIBS})