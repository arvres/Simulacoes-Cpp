#include "atomic_lab/core/ChemicalElement.hpp"

namespace atomic_lab::core {

std::string categoryToString(ElementCategory category) {
    switch (category) {
        case ElementCategory::AlkaliMetal:         return "Metal Alcalino";
        case ElementCategory::AlkalineEarthMetal:  return "Metal Alcalino-Terroso";
        case ElementCategory::TransitionMetal:     return "Metal de Transição";
        case ElementCategory::PostTransitionMetal: return "Metal Pós-Transição";
        case ElementCategory::Metalloid:           return "Semimetal";
        case ElementCategory::ReactiveNonmetal:    return "Ametal Reativo";
        case ElementCategory::NobleGas:            return "Gás Nobre";
        case ElementCategory::Lanthanide:          return "Lantanídeo";
        case ElementCategory::Actinide:            return "Actinídeo";
        default:                                   return "Desconhecido";
    }
}

std::array<float, 4> categoryToColor(ElementCategory category) {
    switch (category) {
        case ElementCategory::AlkaliMetal:         return {0.92f, 0.34f, 0.34f, 1.0f}; // Coral Vermelho
        case ElementCategory::AlkalineEarthMetal:  return {0.95f, 0.62f, 0.24f, 1.0f}; // Âmbar
        case ElementCategory::TransitionMetal:     return {0.32f, 0.56f, 0.88f, 1.0f}; // Azul Cobalto
        case ElementCategory::PostTransitionMetal: return {0.30f, 0.72f, 0.68f, 1.0f}; // Verde-Água
        case ElementCategory::Metalloid:           return {0.42f, 0.78f, 0.48f, 1.0f}; // Verde Esmeralda
        case ElementCategory::ReactiveNonmetal:    return {0.20f, 0.80f, 0.90f, 1.0f}; // Ciano
        case ElementCategory::NobleGas:            return {0.68f, 0.45f, 0.92f, 1.0f}; // Violeta
        case ElementCategory::Lanthanide:          return {0.86f, 0.44f, 0.72f, 1.0f}; // Magenta
        case ElementCategory::Actinide:            return {0.80f, 0.36f, 0.54f, 1.0f}; // Carmim
        default:                                   return {0.45f, 0.50f, 0.58f, 1.0f}; // Cinza Ardósia
    }
}

} // namespace atomic_lab::core
