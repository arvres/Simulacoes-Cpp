#pragma once

#include "atomic_lab/core/ChemicalElement.hpp"
#include <functional>
#include <optional>
#include <string>

namespace atomic_lab::ui {

class PeriodicTablePanel {
public:
    using ElementSelectedCallback = std::function<void(const core::ChemicalElement&)>;

    void render(int selectedAtomicNumber, const ElementSelectedCallback& onSelect);

private:
    char searchBuffer_[128] = {};
    std::optional<core::ElementCategory> highlightedCategory_;
};

} // namespace atomic_lab::ui
