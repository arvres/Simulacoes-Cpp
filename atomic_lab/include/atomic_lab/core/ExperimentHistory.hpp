#pragma once

#include "atomic_lab/core/AtomState.hpp"
#include "atomic_lab/core/VariationAnalyzer.hpp"
#include <string>
#include <vector>

namespace atomic_lab::core {

struct ParticleDelta {
    int protons = 0;
    int neutrons = 0;
    int electrons = 0;

    std::string describe() const;
};

struct ExperimentEntry {
    int stepIndex = 0;
    AtomState beforeState;
    AtomState afterState;
    ParticleDelta delta;
    std::string actionDescription;
    VariationReport variation;
};

class ExperimentHistory {
public:
    explicit ExperimentHistory(const AtomState& initialState);

    void reset(const AtomState& newBaselineState);
    void recordTransition(const AtomState& nextState, const std::string& actionDescription);

    bool canUndo() const;
    bool canRedo() const;

    AtomState undo();
    AtomState redo();

    const AtomState& currentState() const { return currentState_; }
    const AtomState& baselineState() const { return baselineState_; }
    const std::vector<ExperimentEntry>& entries() const { return entries_; }
    size_t activeCursor() const { return cursor_; }

private:
    AtomState baselineState_;
    AtomState currentState_;
    std::vector<ExperimentEntry> entries_;
    size_t cursor_ = 0; // Número de entradas ativas (0..entries_.size())
};

} // namespace atomic_lab::core
