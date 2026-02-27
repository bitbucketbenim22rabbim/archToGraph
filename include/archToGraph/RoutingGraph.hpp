#pragma once

#include "archToGraph/GridNode.hpp"

#include <cstddef>
#include <unordered_map>
#include <vector>

namespace archToGraph {

/**
 * @brief Directed routing graph built from FPGA placement and wire data.
 *
 * Nodes are identified by a dense, zero-based integer ID assigned in insertion
 * order.  Edges are directed and stored as an adjacency list.
 */
class RoutingGraph {
public:
    using NodeId = std::size_t;

    /**
     * Adds a node to the graph and returns its assigned ID.
     * The node's own id() field is updated to match the assigned ID.
     */
    NodeId addNode(GridNode node);

    /**
     * Adds a directed edge from @p from to @p to.
     * Both node IDs must already exist in the graph.
     */
    void addEdge(NodeId from, NodeId to);

    /** Returns a reference to the node with the given ID. */
    const GridNode& getNode(NodeId id) const;

    /**
     * Returns the list of successor (direct child) node IDs for @p id.
     * Returns an empty vector if @p id has no outgoing edges.
     */
    const std::vector<NodeId>& getSuccessors(NodeId id) const;

    /** Total number of nodes. */
    std::size_t nodeCount() const noexcept;

    /** Total number of directed edges. */
    std::size_t edgeCount() const noexcept;

    /** Read-only access to all nodes (indexed by NodeId). */
    const std::vector<GridNode>& nodes() const noexcept;

private:
    std::vector<GridNode>                              nodes_;
    std::unordered_map<NodeId, std::vector<NodeId>>    adjacency_;
    std::size_t                                        edgeCount_ = 0;

    static const std::vector<NodeId> kEmptySuccessors_;
};

} // namespace archToGraph
