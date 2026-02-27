#include "archToGraph/PL_Class.hpp"
#include <utility>

namespace archToGraph {

PL_Class::PL_Class(std::string id, PinList outputPins, PinList inputPins)
    : id_(std::move(id))
    , outputPins_(std::move(outputPins))
    , inputPins_(std::move(inputPins))
{}

const std::string& PL_Class::getId() const noexcept        { return id_; }
const PL_Class::PinList& PL_Class::getOutputPins() const noexcept { return outputPins_; }
const PL_Class::PinList& PL_Class::getInputPins()  const noexcept { return inputPins_; }

} // namespace archToGraph
