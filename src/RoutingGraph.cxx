#include "archToGraph/RoutingGraph.hpp"
#include <stdexcept>

namespace archToGraph {

// Static empty successor list returned when a node has no outgoing edges.
const std::vector<RoutingGraph::NodeId> RoutingGraph::kEmptySuccessors_;

RoutingGraph::NodeId RoutingGraph::addNode(GridNode node) {
    NodeId id = nodes_.size();
    // Reconstruct the node with the authorised final ID.
    if (node.getKind() == GridNode::Kind::WIRE) {
        nodes_.emplace_back(id, node.getWireId(), node.getWireLength());
    } else {
        nodes_.emplace_back(id, node.getKind(), node.getPlId(), node.getPinName());
    }
    return id;
}

void RoutingGraph::addEdge(NodeId from, NodeId to) {
    if (from >= nodes_.size() || to >= nodes_.size()) {
        throw std::out_of_range("RoutingGraph::addEdge: node ID out of range");
    }
    adjacency_[from].push_back(to);
    ++edgeCount_;
}

const GridNode& RoutingGraph::getNode(NodeId id) const {
    if (id >= nodes_.size()) {
        throw std::out_of_range("RoutingGraph::getNode: node ID out of range");
    }
    return nodes_[id];
}

const std::vector<RoutingGraph::NodeId>&
RoutingGraph::getSuccessors(NodeId id) const {
    auto it = adjacency_.find(id);
    if (it == adjacency_.end()) return kEmptySuccessors_;
    return it->second;
}

std::size_t RoutingGraph::nodeCount() const noexcept { return nodes_.size(); }
std::size_t RoutingGraph::edgeCount() const noexcept { return edgeCount_; }
const std::vector<GridNode>& RoutingGraph::nodes() const noexcept { return nodes_; }

} // namespace archToGraph
