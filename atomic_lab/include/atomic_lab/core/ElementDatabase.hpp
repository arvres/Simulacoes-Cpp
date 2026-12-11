#pragma once

#include "atomic_lab/core/ChemicalElement.hpp"
#include <optional>
#include <string>
#include <vector>

namespace atomic_lab::core {

class ElementDatabase {
public:
    static const ElementDatabase& instance();

    const std::vector<ChemicalElement>& allElements() const;
    std::optional<ChemicalElement> findByAtomicNumber(int z) const;
    std::optional<ChemicalElement> findBySymbol(const std::string& symbol) const;
    std::vector<ChemicalElement> search(const std::string& query) const;
    std::vector<ChemicalElement> filterByCategory(ElementCategory category) const;

private:
    ElementDatabase();
    void initializeElements();

    std::vector<ChemicalElement> elements_;
};

} // namespace atomic_lab::core
