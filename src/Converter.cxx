#include "archToGraph/Converter.hpp"
#include "archToGraph/GridNode.hpp"

#include <stdexcept>

namespace archToGraph {

// ---- public API -----------------------------------------------------------

RoutingGraph Converter::convert(const std::vector<PL_Class>& placements,
                                 const std::vector<RT_Class>& wires) {
    // Reset internal state for a fresh conversion.
    graph_      = RoutingGraph{};
    wireIndex_  .clear();
    srcIndex_   .clear();
    inputIndex_ .clear();

    // 1) Create SRC nodes for every output pin.
    for (const auto& pl : placements) {
        for (const auto& pin : pl.getOutputPins()) {
            getOrCreateSrc(pl.getId(), pin);
        }
    }

    // 2) Create INPUT nodes for every input pin.
    for (const auto& pl : placements) {
        for (const auto& pin : pl.getInputPins()) {
            getOrCreateInput(pl.getId(), pin);
        }
    }

    // 3) Create WIRE nodes for every RT_Class.
    for (const auto& wire : wires) {
        getOrCreateWire(wire.getWireId(), wire.getLengthValue());
    }

    // 4) Add directed edges from parent/child relationships.
    //    Build a quick lookup: wireId -> RT_Class (for length when creating
    //    on-demand).
    for (const auto& wire : wires) {
        RoutingGraph::NodeId wireNodeId = wireIndex_.at(wire.getWireId());

        // parentWire -> thisWire
        for (const auto& parentId : wire.getParents()) {
            auto it = wireIndex_.find(parentId);
            if (it == wireIndex_.end()) {
                throw std::runtime_error(
                    "Converter: parent wire '" + parentId
                    + "' referenced by '" + wire.getWireId()
                    + "' was not found in the wire collection.");
            }
            graph_.addEdge(it->second, wireNodeId);
        }

        // thisWire -> childWire
        for (const auto& childId : wire.getChildren()) {
            auto it = wireIndex_.find(childId);
            if (it == wireIndex_.end()) {
                throw std::runtime_error(
                    "Converter: child wire '" + childId
                    + "' referenced by '" + wire.getWireId()
                    + "' was not found in the wire collection.");
            }
            graph_.addEdge(wireNodeId, it->second);
        }
    }

    return graph_;
}

// ---- TODO stubs (pin-to-wire attachment) ----------------------------------

void Converter::attachOutputPinToWire(const std::string& /*plId*/,
                                       const std::string& /*pinName*/,
                                       const std::string& /*wireId*/) {
    // TODO: implement once pin-to-wire mapping is known.
    // Expected implementation:
    //   NodeId src  = getOrCreateSrc(plId, pinName);
    //   NodeId wire = getOrCreateWire(wireId, <length>);
    //   graph_.addEdge(src, wire);
}

void Converter::attachWireToInputPin(const std::string& /*wireId*/,
                                      const std::string& /*plId*/,
                                      const std::string& /*pinName*/) {
    // TODO: implement once wire-to-pin mapping is known.
    // Expected implementation:
    //   NodeId wire  = getOrCreateWire(wireId, <length>);
    //   NodeId input = getOrCreateInput(plId, pinName);
    //   graph_.addEdge(wire, input);
}

// ---- private helpers ------------------------------------------------------

std::string Converter::pinKey(const std::string& plId,
                               const std::string& pinName) {
    return plId + ':' + pinName;
}

RoutingGraph::NodeId Converter::getOrCreateSrc(const std::string& plId,
                                                const std::string& pinName) {
    auto key = pinKey(plId, pinName);
    auto it  = srcIndex_.find(key);
    if (it != srcIndex_.end()) return it->second;

    GridNode node(0 /*provisional*/, GridNode::Kind::SRC, plId, pinName);
    RoutingGraph::NodeId id = graph_.addNode(std::move(node));
    srcIndex_.emplace(std::move(key), id);
    return id;
}

RoutingGraph::NodeId Converter::getOrCreateInput(const std::string& plId,
                                                  const std::string& pinName) {
    auto key = pinKey(plId, pinName);
    auto it  = inputIndex_.find(key);
    if (it != inputIndex_.end()) return it->second;

    GridNode node(0 /*provisional*/, GridNode::Kind::INPUT, plId, pinName);
    RoutingGraph::NodeId id = graph_.addNode(std::move(node));
    inputIndex_.emplace(std::move(key), id);
    return id;
}

RoutingGraph::NodeId Converter::getOrCreateWire(const std::string& wireId,
                                                 int lengthValue) {
    auto it = wireIndex_.find(wireId);
    if (it != wireIndex_.end()) return it->second;

    GridNode node(0 /*provisional*/, wireId, lengthValue);
    RoutingGraph::NodeId id = graph_.addNode(std::move(node));
    wireIndex_.emplace(wireId, id);
    return id;
}

} // namespace archToGraph
