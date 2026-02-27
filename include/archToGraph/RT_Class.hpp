#pragma once

#include <string>
#include <vector>

namespace archToGraph {

/**
 * @brief Represents a routing wire segment in the FPGA fabric.
 *
 * Each RT_Class has:
 *  - a unique wire identifier
 *  - a length category (one of 1, 2, 4, or 10)
 *  - zero or more parent wire IDs (wires that feed into this one)
 *  - zero or more child  wire IDs (wires that this one feeds into)
 *
 * The Converter uses parent/child relationships to build directed graph edges:
 *   parentWire -> thisWire -> childWire
 */
class RT_Class {
public:
    /** Allowed wire length categories. */
    enum class Length : int { L1 = 1, L2 = 2, L4 = 4, L10 = 10 };

    /**
     * @param wireId Unique identifier for this wire segment.
     * @param length Length category of this segment.
     */
    RT_Class(std::string wireId, Length length);

    /** Returns the wire identifier. */
    const std::string& getWireId() const noexcept;

    /** Returns the length category. */
    Length getLength() const noexcept;

    /** Returns the integer value of the length category. */
    int getLengthValue() const noexcept;

    /** Returns IDs of parent wires (feeds into this wire). */
    const std::vector<std::string>& getParents() const noexcept;

    /** Returns IDs of child wires (this wire feeds into). */
    const std::vector<std::string>& getChildren() const noexcept;

    /** Registers a parent wire by ID. */
    void addParent(std::string parentId);

    /** Registers a child wire by ID. */
    void addChild(std::string childId);

private:
    std::string              wireId_;
    Length                   length_;
    std::vector<std::string> parents_;
    std::vector<std::string> children_;
};

} // namespace archToGraph
