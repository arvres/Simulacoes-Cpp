#pragma once

#include <glm/glm.hpp>

namespace atomic_lab::render {

enum class ViewScalePreset {
    NucleusFocus,
    StandardAtom,
    WideOrbital
};

class Camera3D {
public:
    Camera3D();

    void orbit(float deltaYaw, float deltaPitch);
    void pan(float deltaX, float deltaY);
    void zoom(float deltaScroll);
    void setScalePreset(ViewScalePreset preset);
    void reset();
    void update(float dt);

    glm::mat4 viewMatrix() const;
    glm::mat4 projectionMatrix(float aspectRatio) const;
    glm::vec3 position() const;
    float distance() const { return currentDistance_; }

private:
    float yaw_ = 0.6f;
    float pitch_ = 0.35f;
    float targetYaw_ = 0.6f;
    float targetPitch_ = 0.35f;

    float currentDistance_ = 14.0f;
    float targetDistance_ = 14.0f;

    glm::vec3 targetCenter_{0.0f, 0.0f, 0.0f};
    glm::vec3 desiredCenter_{0.0f, 0.0f, 0.0f};
};

} // namespace atomic_lab::render
