#pragma once

#include "atomic_lab/core/AtomState.hpp"
#include "atomic_lab/render/AtomSimulationView.hpp"
#include "atomic_lab/render/Camera3D.hpp"

namespace atomic_lab::ui {

class HudOverlay {
public:
    void render(const core::AtomState& atom,
                render::Camera3D& camera,
                render::AtomSimulationView& simView,
                float viewportX,
                float viewportY,
                float viewportW,
                float viewportH);
};

} // namespace atomic_lab::ui
