#pragma once

#include "atomic_lab/core/AtomState.hpp"
#include "atomic_lab/core/VariationAnalyzer.hpp"

namespace atomic_lab::ui {

class ScientificInfoPanel {
public:
    void render(const core::AtomState& atom, const core::VariationReport& report);
};

} // namespace atomic_lab::ui
