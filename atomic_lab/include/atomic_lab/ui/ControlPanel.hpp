#pragma once

#include "atomic_lab/core/AtomState.hpp"
#include "atomic_lab/core/ExperimentHistory.hpp"
#include <functional>

namespace atomic_lab::ui {

class ControlPanel {
public:
    void render(core::ExperimentHistory& history,
                const std::function<void()>& onResetToBaseline);
};

} // namespace atomic_lab::ui
