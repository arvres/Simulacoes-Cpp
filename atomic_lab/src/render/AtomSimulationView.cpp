#include "atomic_lab/render/AtomSimulationView.hpp"
#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>

namespace atomic_lab::render {

namespace {

constexpr float kPi = 3.14159265358979323846f;

// Cores científicas distintas para cada tipo de partícula
const glm::vec4 kProtonColor  = {0.95f, 0.24f, 0.28f, 1.0f}; // Vermelho vibrante
const glm::vec4 kNeutronColor = {0.22f, 0.52f, 0.96f, 1.0f}; // Azul cobalto
const glm::vec4 kElectronColor = {0.10f, 0.92f, 0.96f, 1.0f}; // Ciano luminoso

} // namespace

void AtomSimulationView::syncWithAtom(const core::AtomState& atom) {
    if (atom.protons() != lastProtons_ || atom.neutrons() != lastNeutrons_) {
        rebuildNucleus(atom.protons(), atom.neutrons());
        lastProtons_ = atom.protons();
        lastNeutrons_ = atom.neutrons();
    }

    if (atom.electrons() != lastElectrons_ || atom.protons() != lastProtons_) {
        rebuildElectrons(atom.electronShells());
        lastElectrons_ = atom.electrons();
    }
}

void AtomSimulationView::rebuildNucleus(int protons, int neutrons) {
    baseNucleonPositions_.clear();
    nucleons_.clear();

    int total = protons + neutrons;
    if (total <= 0) return;

    // Empacotamento compacto em camadas esféricas via ângulo áureo (Fibonacci sphere)
    // Intercala prótons e nêutrons para distribuição nuclear visualmente realista
    const float nucleonRadius = 0.24f;
    const float goldenAngle = kPi * (3.0f - std::sqrt(5.0f));

    int pLeft = protons;
    int nLeft = neutrons;

    for (int i = 0; i < total; ++i) {
        bool isProton = false;
        if (pLeft > 0 && nLeft > 0) {
            isProton = (i % 2 == 0) ? (pLeft >= nLeft) : (pLeft > nLeft);
            if (i % 2 == 0 && pLeft > 0) isProton = true;
        } else {
            isProton = (pLeft > 0);
        }

        if (isProton) --pLeft;
        else --nLeft;

        glm::vec3 pos(0.0f);
        if (total > 1) {
            float t = (static_cast<float>(i) + 0.5f) / static_cast<float>(total);
            float radialScale = 0.42f * std::cbrt(static_cast<float>(i) + 0.35f);
            float y = 1.0f - 2.0f * t;
            float r = std::sqrt(std::max(0.0f, 1.0f - y * y));
            float theta = goldenAngle * static_cast<float>(i);
            pos = glm::vec3(std::cos(theta) * r, y, std::sin(theta) * r) * radialScale;
        }

        baseNucleonPositions_.push_back(pos);
        nucleons_.push_back(ParticleVisual{
            pos,
            isProton ? kProtonColor : kNeutronColor,
            nucleonRadius,
            true
        });
    }
}

void AtomSimulationView::rebuildElectrons(const std::vector<int>& shells) {
    electronOrbits_.clear();
    electrons_.clear();
    orbitRings_.clear();

    for (size_t s = 0; s < shells.size(); ++s) {
        int count = shells[s];
        if (count <= 0) continue;

        float radius = 2.6f + static_cast<float>(s) * 1.45f;
        glm::vec3 tilt(
            0.38f * std::sin(static_cast<float>(s) * 1.7f + 0.4f),
            0.25f * static_cast<float>(s),
            0.42f * std::cos(static_cast<float>(s) * 1.3f)
        );

        glm::mat4 rot(1.0f);
        rot = glm::rotate(rot, tilt.x, glm::vec3(1.0f, 0.0f, 0.0f));
        rot = glm::rotate(rot, tilt.y, glm::vec3(0.0f, 1.0f, 0.0f));
        rot = glm::rotate(rot, tilt.z, glm::vec3(0.0f, 0.0f, 1.0f));

        orbitRings_.push_back(OrbitRingVisual{
            radius,
            tilt,
            glm::vec4(0.15f, 0.72f, 0.88f, 0.28f)
        });

        float speed = (2.1f / (1.0f + 0.45f * static_cast<float>(s))) * ((s % 2 == 0) ? 1.0f : -1.0f);

        for (int e = 0; e < count; ++e) {
            float angle = (2.0f * kPi * static_cast<float>(e)) / static_cast<float>(count);
            ElectronOrbitData data;
            data.shellIndex = static_cast<int>(s);
            data.radius = radius;
            data.angle = angle;
            data.angularSpeed = speed;
            data.rotationMatrix = rot;
            electronOrbits_.push_back(data);

            glm::vec3 localPos(std::cos(angle) * radius, 0.0f, std::sin(angle) * radius);
            glm::vec3 worldPos = glm::vec3(rot * glm::vec4(localPos, 1.0f));
            electrons_.push_back(ParticleVisual{
                worldPos,
                kElectronColor,
                0.15f,
                false
            });
        }
    }
}

void AtomSimulationView::update(float dt) {
    if (paused_) return;
    time_ += dt * speedMultiplier_;

    // Vibração sutil de ponto zero no núcleo
    for (size_t i = 0; i < nucleons_.size(); ++i) {
        float phase = static_cast<float>(i) * 1.37f;
        glm::vec3 jitter(
            std::sin(time_ * 4.2f + phase),
            std::cos(time_ * 3.7f + phase * 1.3f),
            std::sin(time_ * 4.8f - phase)
        );
        nucleons_[i].position = baseNucleonPositions_[i] + jitter * 0.015f;
    }

    // Movimento orbital contínuo dos elétrons
    for (size_t i = 0; i < electronOrbits_.size(); ++i) {
        auto& orb = electronOrbits_[i];
        orb.angle += orb.angularSpeed * dt * speedMultiplier_;
        glm::vec3 localPos(std::cos(orb.angle) * orb.radius, 0.0f, std::sin(orb.angle) * orb.radius);
        electrons_[i].position = glm::vec3(orb.rotationMatrix * glm::vec4(localPos, 1.0f));
    }
}

} // namespace atomic_lab::render
