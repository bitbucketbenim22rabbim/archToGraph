#pragma once

#include <string>
#include <cstddef>

namespace archToGraph {

/**
 * @brief A node in the routing graph.
 *
 * A GridNode can represent one of three kinds:
 *  - SRC   : an output pin of a PL_Class (source of a signal)
 *  - INPUT : an input pin  of a PL_Class (sink  of a signal)
 *  - WIRE  : a routing wire segment (RT_Class)
 *
 * Node identity:
 *  - SRC/INPUT nodes are keyed by (plId, pinName, kind).
 *  - WIRE      nodes are keyed by wireId.
 */
class GridNode {
public:
    /** Discriminates what physical entity this node represents. */
    enum class Kind { SRC, INPUT, WIRE };

    /**
     * Constructs a pin node (SRC or INPUT).
     *
     * @param id      Numeric ID assigned by the RoutingGraph.
     * @param kind    Must be Kind::SRC or Kind::INPUT.
     * @param plId    Identifier of the owning PL_Class.
     * @param pinName Name of the pin within that PL_Class.
     */
    GridNode(std::size_t id, Kind kind,
             std::string plId, std::string pinName);

    /**
     * Constructs a wire node (WIRE).
     *
     * @param id          Numeric ID assigned by the RoutingGraph.
     * @param wireId      Identifier of the RT_Class wire segment.
     * @param wireLength  Integer length category (1, 2, 4, or 10).
     */
    GridNode(std::size_t id,
             std::string wireId, int wireLength);

    /** Returns the numeric node ID. */
    std::size_t getId() const noexcept;

    /** Returns the node kind. */
    Kind getKind() const noexcept;

    // ---- Pin-node accessors (valid for SRC / INPUT) ----------------------

    /** Returns the placement ID.  Meaningful only for SRC / INPUT nodes. */
    const std::string& getPlId() const noexcept;

    /** Returns the pin name.  Meaningful only for SRC / INPUT nodes. */
    const std::string& getPinName() const noexcept;

    // ---- Wire-node accessors (valid for WIRE) ----------------------------

    /** Returns the wire segment ID.  Meaningful only for WIRE nodes. */
    const std::string& getWireId() const noexcept;

    /** Returns the integer length category.  Meaningful only for WIRE nodes. */
    int getWireLength() const noexcept;

private:
    std::size_t id_;
    Kind        kind_;

    // Pin fields
    std::string plId_;
    std::string pinName_;

    // Wire fields
    std::string wireId_;
    int         wireLength_ = 0;
};

} // namespace archToGraph
