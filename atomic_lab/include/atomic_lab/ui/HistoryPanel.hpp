#pragma once

#include "atomic_lab/core/ExperimentHistory.hpp"

namespace atomic_lab::ui {

class HistoryPanel {
public:
    void render(core::ExperimentHistory& history);
};

} // namespace atomic_lab::ui
