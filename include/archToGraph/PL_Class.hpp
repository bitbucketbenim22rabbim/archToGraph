#pragma once

#include <string>
#include <vector>

namespace archToGraph {

/**
 * @brief Represents a physically placed FPGA object.
 *
 * A PL_Class holds an identifier and lists of named input and output pins.
 * Output pins become SRC nodes; input pins become INPUT nodes in the routing
 * graph.
 */
class PL_Class {
public:
    using PinList = std::vector<std::string>;

    /**
     * @param id         Unique identifier for this placement.
     * @param outputPins Names of the output (source) pins.
     * @param inputPins  Names of the input (sink) pins.
     */
    PL_Class(std::string id, PinList outputPins, PinList inputPins);

    /** Returns the placement identifier. */
    const std::string& getId() const noexcept;

    /** Returns the list of output pin names. */
    const PinList& getOutputPins() const noexcept;

    /** Returns the list of input pin names. */
    const PinList& getInputPins() const noexcept;

private:
    std::string id_;
    PinList     outputPins_;
    PinList     inputPins_;
};

} // namespace archToGraph
