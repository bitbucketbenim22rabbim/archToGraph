#pragma once

#include "archToGraph/PL_Class.hpp"
#include "archToGraph/RT_Class.hpp"
#include "archToGraph/RoutingGraph.hpp"

#include <string>
#include <unordered_map>
#include <vector>

namespace archToGraph {

/**
 * @brief Converts PL_Class and RT_Class collections into a RoutingGraph.
 *
 * Conversion rules
 * ----------------
 * 1. For every output pin of every PL_Class a SRC  GridNode is created.
 * 2. For every input  pin of every PL_Class an INPUT GridNode is created.
 * 3. For every RT_Class a WIRE GridNode is created, carrying the wire's
 *    length category.
 * 4. Directed edges are added for each parent/child relationship declared in
 *    the RT_Class objects:
 *      parentWire -> wire
 *      wire       -> childWire
 *
 * Uniqueness guarantee
 * --------------------
 * - Pin  nodes are keyed by (plId, pinName, kind) — duplicates are reused.
 * - Wire nodes are keyed by wireId               — duplicates are reused.
 *
 * TODO hooks (pin-to-wire attachment)
 * ------------------------------------
 * The current converter does **not** attach pin nodes to wire nodes because
 * the mapping between FPGA pins and specific wire segments is architecture-
 * dependent and not encoded in PL_Class / RT_Class.
 *
 * To add pin→wire or wire→pin edges, extend the following methods:
 *   - Converter::attachOutputPinToWire(plId, pinName, wireId)
 *   - Converter::attachWireToInputPin(wireId, plId, pinName)
 *
 * These stubs exist as public no-ops below and can be implemented once the
 * pin-to-wire mapping is available.
 */
class Converter {
public:
    /**
     * Converts the supplied placements and wires into a RoutingGraph.
     *
     * @param placements  Collection of placed FPGA objects.
     * @param wires       Collection of routing wire segments.
     * @return            The fully populated routing graph.
     */
    RoutingGraph convert(const std::vector<PL_Class>& placements,
                         const std::vector<RT_Class>& wires);

    // ---- TODO hooks for pin-to-wire attachment ---------------------------

    /**
     * @todo Implement once pin-to-wire mapping is known.
     *       Should add a directed edge: SRC-node(plId,pinName) → WIRE-node(wireId).
     */
    void attachOutputPinToWire(const std::string& plId,
                               const std::string& pinName,
                               const std::string& wireId);

    /**
     * @todo Implement once wire-to-pin mapping is known.
     *       Should add a directed edge: WIRE-node(wireId) → INPUT-node(plId,pinName).
     */
    void attachWireToInputPin(const std::string& wireId,
                              const std::string& plId,
                              const std::string& pinName);

private:
    // Internal state populated during a single convert() call.
    RoutingGraph                           graph_;
    std::unordered_map<std::string, RoutingGraph::NodeId> wireIndex_;   ///< wireId  -> nodeId
    std::unordered_map<std::string, RoutingGraph::NodeId> srcIndex_;    ///< "plId:pin" -> nodeId
    std::unordered_map<std::string, RoutingGraph::NodeId> inputIndex_;  ///< "plId:pin" -> nodeId

    /** Returns the composite key used to de-duplicate pin nodes. */
    static std::string pinKey(const std::string& plId,
                              const std::string& pinName);

    /** Returns (or creates) the NodeId for a SRC node. */
    RoutingGraph::NodeId getOrCreateSrc(const std::string& plId,
                                        const std::string& pinName);

    /** Returns (or creates) the NodeId for an INPUT node. */
    RoutingGraph::NodeId getOrCreateInput(const std::string& plId,
                                          const std::string& pinName);

    /** Returns (or creates) the NodeId for a WIRE node. */
    RoutingGraph::NodeId getOrCreateWire(const std::string& wireId,
                                         int lengthValue);
};

} // namespace archToGraph
