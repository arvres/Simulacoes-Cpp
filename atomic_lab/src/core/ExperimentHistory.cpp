#include "atomic_lab/core/ExperimentHistory.hpp"
#include <sstream>

namespace atomic_lab::core {

std::string ParticleDelta::describe() const {
    std::ostringstream oss;
    auto append = [&](int val, const char* label) {
        if (val == 0) return;
        if (oss.tellp() > 0) oss << ", ";
        oss << (val > 0 ? "+" : "") << val << " " << label;
    };
    append(protons, "p⁺");
    append(neutrons, "n⁰");
    append(electrons, "e⁻");
    return oss.tellp() > 0 ? oss.str() : "Sem alteração";
}

ExperimentHistory::ExperimentHistory(const AtomState& initialState)
    : baselineState_(initialState), currentState_(initialState) {}

void ExperimentHistory::reset(const AtomState& newBaselineState) {
    baselineState_ = newBaselineState;
    currentState_ = newBaselineState;
    entries_.clear();
    cursor_ = 0;
}

void ExperimentHistory::recordTransition(const AtomState& nextState, const std::string& actionDescription) {
    if (nextState == currentState_) return;

    // Se estávamos no meio do histórico após Undo, descarta o ramo futuro
    if (cursor_ < entries_.size()) {
        entries_.erase(entries_.begin() + static_cast<std::ptrdiff_t>(cursor_), entries_.end());
    }

    ExperimentEntry entry;
    entry.stepIndex = static_cast<int>(entries_.size()) + 1;
    entry.beforeState = currentState_;
    entry.afterState = nextState;
    entry.delta = ParticleDelta{
        nextState.protons() - currentState_.protons(),
        nextState.neutrons() - currentState_.neutrons(),
        nextState.electrons() - currentState_.electrons()
    };
    entry.actionDescription = actionDescription;
    entry.variation = VariationAnalyzer::analyze(
        currentState_, nextState, baselineState_.protons(), baselineState_.neutrons()
    );

    entries_.push_back(entry);
    cursor_ = entries_.size();
    currentState_ = nextState;
}

bool ExperimentHistory::canUndo() const {
    return cursor_ > 0;
}

bool ExperimentHistory::canRedo() const {
    return cursor_ < entries_.size();
}

AtomState ExperimentHistory::undo() {
    if (!canUndo()) return currentState_;
    --cursor_;
    currentState_ = entries_[cursor_].beforeState;
    return currentState_;
}

AtomState ExperimentHistory::redo() {
    if (!canRedo()) return currentState_;
    currentState_ = entries_[cursor_].afterState;
    ++cursor_;
    return currentState_;
}

} // namespace atomic_lab::core
