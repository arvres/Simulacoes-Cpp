cmake_minimum_required(VERSION 3.14)
project(BlackHoleSimulation VERSION 3.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Permite encontrar OpenGL tanto com GLVND quanto legado no Linux/Windows/macOS
set(OpenGL_GL_PREFERENCE GLVND)

find_package(OpenGL REQUIRED)

# Tenta localizar GLFW via pacote do sistema; se não achar, baixa via FetchContent (sem exigir Git)
find_package(glfw3 3.3 QUIET)
if(NOT glfw3_FOUND)
    message(STATUS "GLFW3 não encontrado no sistema. Baixando pacote GLFW 3.4 via FetchContent...")
    include(FetchContent)
    if(POLICY CMP0135)
        cmake_policy(SET CMP0135 NEW)
    endif()
    FetchContent_Declare(
        glfw
        URL https://github.com/glfw/glfw/archive/refs/tags/3.4.zip
    )
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(glfw)
endif()

add_executable(black_hole_simulation main.cpp)

target_link_libraries(black_hole_simulation PRIVATE
    glfw
    OpenGL::GL
)

if(UNIX AND NOT APPLE)
    target_link_libraries(black_hole_simulation PRIVATE m dl pthread)
elseif(WIN32)
    target_link_libraries(black_hole_simulation PRIVATE gdi32)
endif()

if(MSVC)
    target_compile_options(black_hole_simulation PRIVATE /W4 /O2)
else()
    target_compile_options(black_hole_simulation PRIVATE -Wall -Wextra -Wpedantic -O2)
    # Linka runtime C/C++ estaticamente no MinGW para evitar erros de DLL ausente ao abrir o .exe
    if(MINGW)
        target_link_options(black_hole_simulation PRIVATE -static-libgcc -static-libstdc++)
    endif()
endif()
