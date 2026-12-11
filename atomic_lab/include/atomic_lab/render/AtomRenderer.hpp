#pragma once

#include "atomic_lab/render/AtomSimulationView.hpp"
#include "atomic_lab/render/Camera3D.hpp"
#include "atomic_lab/render/Shader.hpp"

namespace atomic_lab::render {

class AtomRenderer {
public:
    AtomRenderer() = default;
    ~AtomRenderer();

    bool initialize();
    void render(const AtomSimulationView& simView,
                const Camera3D& camera,
                int viewportWidth,
                int viewportHeight);
    void shutdown();

private:
    void createSphereMesh(int sectors, int stacks);
    void createCircleMesh(int segments);

    Shader particleShader_;
    Shader orbitShader_;

    unsigned int sphereVao_ = 0;
    unsigned int sphereVbo_ = 0;
    unsigned int sphereEbo_ = 0;
    int sphereIndexCount_ = 0;

    unsigned int orbitVao_ = 0;
    unsigned int orbitVbo_ = 0;
    int orbitVertexCount_ = 0;
};

} // namespace atomic_lab::render
