cmake_minimum_required(VERSION 3.20)
project(AtomicLab VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# 1. Biblioteca Core (100% independente de interface gráfica)
add_library(atomic_lab_core STATIC
    src/core/ChemicalElement.cpp
    src/core/ElementDatabase.cpp
    src/core/IsotopeDatabase.cpp
    src/core/AtomState.cpp
    src/core/VariationAnalyzer.cpp
    src/core/ExperimentHistory.cpp
)
target_include_directories(atomic_lab_core PUBLIC include)

# 2. Testes unitários do núcleo científico
enable_testing()
add_executable(test_atomic_lab tests/test_atomic_lab.cpp)
target_link_libraries(test_atomic_lab PRIVATE atomic_lab_core)
add_test(NAME AtomicLabCoreTests COMMAND test_atomic_lab)

# 3. Dependências gráficas para a aplicação desktop
option(ATOMIC_LAB_BUILD_APP "Construir aplicação desktop OpenGL/ImGui" ON)

if(ATOMIC_LAB_BUILD_APP)
    find_package(OpenGL REQUIRED)

    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG        3.4
    )
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(glfw)

    FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG        1.0.1
    )
    FetchContent_MakeAvailable(glm)

    FetchContent_Declare(
        glad
        GIT_REPOSITORY https://github.com/Dav1dde/glad.git
        GIT_TAG        v0.1.36
    )
    FetchContent_MakeAvailable(glad)

    FetchContent_Declare(
        imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG        v1.91.5-docking
    )
    FetchContent_MakeAvailable(imgui)

    add_library(imgui_lib STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
    )
    target_include_directories(imgui_lib PUBLIC
        ${imgui_SOURCE_DIR}
        ${imgui_SOURCE_DIR}/backends
    )
    target_link_libraries(imgui_lib PUBLIC glfw OpenGL::GL)

    add_executable(atomic_lab
        src/main.cpp
        src/render/Camera3D.cpp
        src/render/AtomSimulationView.cpp
        src/render/Shader.cpp
        src/render/AtomRenderer.cpp
        src/ui/Theme.cpp
        src/ui/HudOverlay.cpp
        src/ui/PeriodicTablePanel.cpp
        src/ui/ControlPanel.cpp
        src/ui/ScientificInfoPanel.cpp
        src/ui/HistoryPanel.cpp
    )
    target_include_directories(atomic_lab PRIVATE include)
    target_link_libraries(atomic_lab PRIVATE
        atomic_lab_core
        imgui_lib
        glad
        glm::glm
        glfw
        OpenGL::GL
    )
endif()
