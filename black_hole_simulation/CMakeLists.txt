// Black Hole Simulation with Stars and Gravitational Lensing
// Uses OpenGL and GLFW for visual rendering
// Implements general relativity approximations for light bending

cmake_minimum_required(VERSION 3.10)
project(BlackHoleSimulation)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(black_hole_simulation main.cpp)

target_link_libraries(black_hole_simulation 
    glfw
    ${OPENGL_LIBRARIES}
    m
)