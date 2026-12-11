#include "atomic_lab/render/Camera3D.hpp"
#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>

namespace atomic_lab::render {

Camera3D::Camera3D() = default;

void Camera3D::orbit(float deltaYaw, float deltaPitch) {
    targetYaw_ -= deltaYaw;
    targetPitch_ = std::clamp(targetPitch_ + deltaPitch, -1.45f, 1.45f);
}

void Camera3D::pan(float deltaX, float deltaY) {
    glm::vec3 camPos = position();
    glm::vec3 forward = glm::normalize(targetCenter_ - camPos);
    glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0.0f, 1.0f, 0.0f)));
    glm::vec3 up = glm::normalize(glm::cross(right, forward));

    float scale = currentDistance_ * 0.0018f;
    desiredCenter_ += (-right * deltaX + up * deltaY) * scale;
}

void Camera3D::zoom(float deltaScroll) {
    targetDistance_ = std::clamp(targetDistance_ * (1.0f - deltaScroll * 0.1f), 2.5f, 65.0f);
}

void Camera3D::setScalePreset(ViewScalePreset preset) {
    desiredCenter_ = glm::vec3(0.0f);
    switch (preset) {
        case ViewScalePreset::NucleusFocus:
            targetDistance_ = 4.2f;
            break;
        case ViewScalePreset::StandardAtom:
            targetDistance_ = 14.0f;
            break;
        case ViewScalePreset::WideOrbital:
            targetDistance_ = 28.0f;
            break;
    }
}

void Camera3D::reset() {
    targetYaw_ = 0.6f;
    targetPitch_ = 0.35f;
    targetDistance_ = 14.0f;
    desiredCenter_ = glm::vec3(0.0f);
}

void Camera3D::update(float dt) {
    float alpha = 1.0f - std::exp(-12.0f * dt);
    yaw_ += (targetYaw_ - yaw_) * alpha;
    pitch_ += (targetPitch_ - pitch_) * alpha;
    currentDistance_ += (targetDistance_ - currentDistance_) * alpha;
    targetCenter_ += (desiredCenter_ - targetCenter_) * alpha;
}

glm::vec3 Camera3D::position() const {
    float x = currentDistance_ * std::cos(pitch_) * std::sin(yaw_);
    float y = currentDistance_ * std::sin(pitch_);
    float z = currentDistance_ * std::cos(pitch_) * std::cos(yaw_);
    return targetCenter_ + glm::vec3(x, y, z);
}

glm::mat4 Camera3D::viewMatrix() const {
    return glm::lookAt(position(), targetCenter_, glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 Camera3D::projectionMatrix(float aspectRatio) const {
    return glm::perspective(glm::radians(45.0f), std::max(0.1f, aspectRatio), 0.1f, 200.0f);
}

} // namespace atomic_lab::render
