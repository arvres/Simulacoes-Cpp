#include "atomic_lab/render/AtomRenderer.hpp"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <vector>

namespace atomic_lab::render {

namespace {

const char* kParticleVertexShader = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out vec3 vNormal;
out vec3 vWorldPos;

void main() {
    vec4 worldPos = uModel * vec4(aPos, 1.0);
    vWorldPos = worldPos.xyz;
    vNormal = mat3(transpose(inverse(uModel))) * aNormal;
    gl_Position = uProjection * uView * worldPos;
}
)";

const char* kParticleFragmentShader = R"(
#version 330 core
in vec3 vNormal;
in vec3 vWorldPos;

uniform vec4 uColor;
uniform vec3 uCameraPos;
uniform float uGlow;

out vec4 FragColor;

void main() {
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uCameraPos - vWorldPos);
    vec3 L = normalize(vec3(8.0, 12.0, 10.0) - vWorldPos);
    vec3 H = normalize(L + V);

    float diff = max(dot(N, L), 0.0);
    float spec = pow(max(dot(N, H), 0.0), 48.0);
    float rim  = pow(1.0 - max(dot(N, V), 0.0), 2.5);

    vec3 base = uColor.rgb * (0.28 + 0.72 * diff);
    vec3 highlight = vec3(1.0) * spec * 0.45 + uColor.rgb * rim * (0.45 + uGlow);
    FragColor = vec4(base + highlight, uColor.a);
}
)";

const char* kOrbitVertexShader = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

void main() {
    gl_Position = uProjection * uView * uModel * vec4(aPos, 1.0);
}
)";

const char* kOrbitFragmentShader = R"(
#version 330 core
uniform vec4 uColor;
out vec4 FragColor;

void main() {
    FragColor = uColor;
}
)";

} // namespace

AtomRenderer::~AtomRenderer() {
    shutdown();
}

bool AtomRenderer::initialize() {
    if (!particleShader_.compileFromSource(kParticleVertexShader, kParticleFragmentShader)) {
        return false;
    }
    if (!orbitShader_.compileFromSource(kOrbitVertexShader, kOrbitFragmentShader)) {
        return false;
    }
    createSphereMesh(24, 16);
    createCircleMesh(96);
    return true;
}

void AtomRenderer::createSphereMesh(int sectors, int stacks) {
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    constexpr float kPi = 3.14159265358979323846f;

    for (int i = 0; i <= stacks; ++i) {
        float stackAngle = kPi / 2.0f - static_cast<float>(i) * kPi / static_cast<float>(stacks);
        float xy = std::cos(stackAngle);
        float z = std::sin(stackAngle);

        for (int j = 0; j <= sectors; ++j) {
            float sectorAngle = static_cast<float>(j) * 2.0f * kPi / static_cast<float>(sectors);
            float x = xy * std::cos(sectorAngle);
            float y = xy * std::sin(sectorAngle);
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);
        }
    }

    for (int i = 0; i < stacks; ++i) {
        int k1 = i * (sectors + 1);
        int k2 = k1 + sectors + 1;
        for (int j = 0; j < sectors; ++j, ++k1, ++k2) {
            if (i != 0) {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }
            if (i != (stacks - 1)) {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }

    sphereIndexCount_ = static_cast<int>(indices.size());
    glGenVertexArrays(1, &sphereVao_);
    glGenBuffers(1, &sphereVbo_);
    glGenBuffers(1, &sphereEbo_);

    glBindVertexArray(sphereVao_);
    glBindBuffer(GL_ARRAY_BUFFER, sphereVbo_);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, sphereEbo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}

void AtomRenderer::createCircleMesh(int segments) {
    std::vector<float> vertices;
    constexpr float kPi = 3.14159265358979323846f;
    for (int i = 0; i < segments; ++i) {
        float angle = (2.0f * kPi * static_cast<float>(i)) / static_cast<float>(segments);
        vertices.push_back(std::cos(angle));
        vertices.push_back(0.0f);
        vertices.push_back(std::sin(angle));
    }
    orbitVertexCount_ = segments;

    glGenVertexArrays(1, &orbitVao_);
    glGenBuffers(1, &orbitVbo_);
    glBindVertexArray(orbitVao_);
    glBindBuffer(GL_ARRAY_BUFFER, orbitVbo_);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
}

void AtomRenderer::render(const AtomSimulationView& simView,
                          const Camera3D& camera,
                          int viewportWidth,
                          int viewportHeight) {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float aspect = (viewportHeight > 0)
                       ? static_cast<float>(viewportWidth) / static_cast<float>(viewportHeight)
                       : 1.0f;
    glm::mat4 view = camera.viewMatrix();
    glm::mat4 proj = camera.projectionMatrix(aspect);

    // 1. Renderizar anéis orbitais
    orbitShader_.use();
    orbitShader_.setMat4("uView", view);
    orbitShader_.setMat4("uProjection", proj);
    glBindVertexArray(orbitVao_);
    for (const auto& ring : simView.orbitRings()) {
        glm::mat4 model(1.0f);
        model = glm::rotate(model, ring.tiltEuler.x, glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::rotate(model, ring.tiltEuler.y, glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::rotate(model, ring.tiltEuler.z, glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::scale(model, glm::vec3(ring.radius));
        orbitShader_.setMat4("uModel", model);
        orbitShader_.setVec4("uColor", ring.color);
        glDrawArrays(GL_LINE_LOOP, 0, orbitVertexCount_);
    }

    // 2. Renderizar núcleons e elétrons
    particleShader_.use();
    particleShader_.setMat4("uView", view);
    particleShader_.setMat4("uProjection", proj);
    particleShader_.setVec3("uCameraPos", camera.position());
    glBindVertexArray(sphereVao_);

    auto drawParticles = [&](const std::vector<ParticleVisual>& list, float glow) {
        particleShader_.setFloat("uGlow", glow);
        for (const auto& p : list) {
            glm::mat4 model = glm::translate(glm::mat4(1.0f), p.position);
            model = glm::scale(model, glm::vec3(p.radius));
            particleShader_.setMat4("uModel", model);
            particleShader_.setVec4("uColor", p.color);
            glDrawElements(GL_TRIANGLES, sphereIndexCount_, GL_UNSIGNED_INT, nullptr);
        }
    };

    drawParticles(simView.nucleons(), 0.25f);
    drawParticles(simView.electrons(), 0.85f);

    glBindVertexArray(0);
}

void AtomRenderer::shutdown() {
    if (sphereVao_) glDeleteVertexArrays(1, &sphereVao_);
    if (sphereVbo_) glDeleteBuffers(1, &sphereVbo_);
    if (sphereEbo_) glDeleteBuffers(1, &sphereEbo_);
    if (orbitVao_) glDeleteVertexArrays(1, &orbitVao_);
    if (orbitVbo_) glDeleteBuffers(1, &orbitVbo_);
    sphereVao_ = sphereVbo_ = sphereEbo_ = orbitVao_ = orbitVbo_ = 0;
}

} // namespace atomic_lab::render
