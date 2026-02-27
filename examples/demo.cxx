/**
 * @file demo.cxx
 * @brief Demonstrates the archToGraph library.
 *
 * Topology used in this demo
 * --------------------------
 *
 *   PL0 (out: Q, clk_out) ---> wire_1a -+
 *                                        +--> wire_4a --> wire_4b --> PL1 (in: D, clk_in)
 *   PL1 (out: Q)          ---> wire_2a -+
 *
 * Wire chain:
 *   wire_1a  (L1 ) -> wire_4a (L4)
 *   wire_2a  (L2 ) -> wire_4a (L4)
 *   wire_4a  (L4 ) -> wire_4b (L4)
 *
 * PL_Class objects
 *   PL0 : outputs={Q, clk_out}, inputs={D, clk_in}
 *   PL1 : outputs={Q},          inputs={D, clk_in}
 */

#include "archToGraph/Converter.hpp"
#include "archToGraph/GridNode.hpp"
#include "archToGraph/PL_Class.hpp"
#include "archToGraph/RT_Class.hpp"
#include "archToGraph/RoutingGraph.hpp"

#include <array>
#include <iostream>
#include <map>
#include <string>
#include <vector>

static std::string kindName(archToGraph::GridNode::Kind k) {
    switch (k) {
        case archToGraph::GridNode::Kind::SRC:   return "SRC";
        case archToGraph::GridNode::Kind::INPUT: return "INPUT";
        case archToGraph::GridNode::Kind::WIRE:  return "WIRE";
    }
    return "UNKNOWN";
}

int main() {
    using namespace archToGraph;

    // -----------------------------------------------------------------------
    // 1. Build PL_Class objects
    // -----------------------------------------------------------------------
    std::vector<PL_Class> placements = {
        PL_Class("PL0", /*outputs=*/{"Q", "clk_out"}, /*inputs=*/{"D", "clk_in"}),
        PL_Class("PL1", /*outputs=*/{"Q"},             /*inputs=*/{"D", "clk_in"}),
    };

    // -----------------------------------------------------------------------
    // 2. Build RT_Class objects (wire chain)
    //
    //   wire_1a (L1) -> wire_4a (L4)
    //   wire_2a (L2) -> wire_4a (L4)
    //   wire_4a (L4) -> wire_4b (L4)
    // -----------------------------------------------------------------------
    RT_Class wire1a("wire_1a", RT_Class::Length::L1);
    RT_Class wire2a("wire_2a", RT_Class::Length::L2);
    RT_Class wire4a("wire_4a", RT_Class::Length::L4);
    RT_Class wire4b("wire_4b", RT_Class::Length::L4);

    // Specify parent relationships only (avoids duplicating edges):
    //   wire_4a has two parents: wire_1a and wire_2a
    wire4a.addParent("wire_1a");
    wire4a.addParent("wire_2a");

    // Use child relationship to specify wire_4a -> wire_4b (different style).
    wire4a.addChild("wire_4b");

    std::vector<RT_Class> wires = {wire1a, wire2a, wire4a, wire4b};

    // -----------------------------------------------------------------------
    // 3. Run conversion
    // -----------------------------------------------------------------------
    Converter conv;
    RoutingGraph graph = conv.convert(placements, wires);

    // -----------------------------------------------------------------------
    // 4. Print summary
    // -----------------------------------------------------------------------
    std::cout << "=== archToGraph demo summary ===\n\n";
    std::cout << "Total nodes : " << graph.nodeCount() << '\n';
    std::cout << "Total edges : " << graph.edgeCount() << '\n';

    // Count by node kind
    std::map<std::string, std::size_t> kindCount;
    // Count wire nodes by length
    std::map<int, std::size_t> wireLenCount;

    for (const auto& node : graph.nodes()) {
        ++kindCount[kindName(node.getKind())];
        if (node.getKind() == GridNode::Kind::WIRE) {
            ++wireLenCount[node.getWireLength()];
        }
    }

    std::cout << "\nNodes by kind:\n";
    for (const auto& [kind, cnt] : kindCount) {
        std::cout << "  " << kind << " : " << cnt << '\n';
    }

    std::cout << "\nWire nodes by length category:\n";
    for (const auto& [len, cnt] : wireLenCount) {
        std::cout << "  L" << len << " : " << cnt << '\n';
    }

    // Print adjacency
    std::cout << "\nEdge list (from -> to):\n";
    for (const auto& node : graph.nodes()) {
        for (auto succ : graph.getSuccessors(node.getId())) {
            const auto& src  = graph.getNode(node.getId());
            const auto& dst  = graph.getNode(succ);
            auto nodeLabel = [](const GridNode& n) -> std::string {
                if (n.getKind() == GridNode::Kind::WIRE)
                    return "WIRE(" + n.getWireId() + ",L" + std::to_string(n.getWireLength()) + ")";
                return kindName(n.getKind()) + "(" + n.getPlId() + ":" + n.getPinName() + ")";
            };
            std::cout << "  [" << node.getId() << "] "
                      << nodeLabel(src) << "  ->  "
                      << "[" << succ << "] "
                      << nodeLabel(dst) << '\n';
        }
    }

    std::cout << "\nDone.\n";
    return 0;
}
