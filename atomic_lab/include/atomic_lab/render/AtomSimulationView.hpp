#pragma once

#include "atomic_lab/core/AtomState.hpp"
#include <glm/glm.hpp>
#include <vector>

namespace atomic_lab::render {

struct ParticleVisual {
    glm::vec3 position;
    glm::vec4 color;
    float radius;
    bool isNucleon;
};

struct OrbitRingVisual {
    float radius;
    glm::vec3 tiltEuler; // Inclinação do plano orbital
    glm::vec4 color;
};

class AtomSimulationView {
public:
    void syncWithAtom(const core::AtomState& atom);
    void update(float dt);

    void setPaused(bool paused) { paused_ = paused; }
    bool isPaused() const { return paused_; }
    void setSpeedMultiplier(float mult) { speedMultiplier_ = mult; }
    float speedMultiplier() const { return speedMultiplier_; }

    const std::vector<ParticleVisual>& nucleons() const { return nucleons_; }
    const std::vector<ParticleVisual>& electrons() const { return electrons_; }
    const std::vector<OrbitRingVisual>& orbitRings() const { return orbitRings_; }

private:
    struct ElectronOrbitData {
        int shellIndex = 0;
        float radius = 1.0f;
        float angle = 0.0f;
        float angularSpeed = 1.0f;
        glm::mat4 rotationMatrix{1.0f};
    };

    void rebuildNucleus(int protons, int neutrons);
    void rebuildElectrons(const std::vector<int>& shells);

    std::vector<glm::vec3> baseNucleonPositions_;
    std::vector<ParticleVisual> nucleons_;
    std::vector<ElectronOrbitData> electronOrbits_;
    std::vector<ParticleVisual> electrons_;
    std::vector<OrbitRingVisual> orbitRings_;

    int lastProtons_ = -1;
    int lastNeutrons_ = -1;
    int lastElectrons_ = -1;

    float time_ = 0.0f;
    float speedMultiplier_ = 1.0f;
    bool paused_ = false;
};

} // namespace atomic_lab::render
