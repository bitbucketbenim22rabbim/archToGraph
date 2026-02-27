# archToGraph

A minimal C++17 library that converts FPGA physical placement and routing-wire
descriptions into a directed routing graph.

## Project layout

```
include/archToGraph/   ← public headers
  PL_Class.hpp         ← physically placed FPGA object (input/output pins)
  RT_Class.hpp         ← routing wire segment (length category, parent/child wires)
  GridNode.hpp         ← graph node (SRC pin | INPUT pin | WIRE segment)
  RoutingGraph.hpp     ← directed graph (nodes + adjacency list)
  Converter.hpp        ← converts PL_Class / RT_Class collections → RoutingGraph
src/                   ← implementation (.cxx files)
examples/demo.cxx      ← demo executable
CMakeLists.txt         ← top-level CMake build file
```

## Prerequisites

* CMake ≥ 3.14
* A C++17-capable compiler (GCC 7+, Clang 5+, MSVC 2017+)
* No external dependencies — STL only

## Build

```bash
# From the repository root:
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Run the demo

```bash
./build/demo
```

Expected output (values may vary with topology changes):

```
=== archToGraph demo summary ===

Total nodes : 11
Total edges : 3

Nodes by kind:
  INPUT : 4
  SRC : 3
  WIRE : 4

Wire nodes by length category:
  L1 : 1
  L2 : 1
  L4 : 2

Edge list (from -> to):
  [7] WIRE(wire_1a,L1)  ->  [9] WIRE(wire_4a,L4)
  [8] WIRE(wire_2a,L2)  ->  [9] WIRE(wire_4a,L4)
  [9] WIRE(wire_4a,L4)  ->  [10] WIRE(wire_4b,L4)

Done.
```

## Key concepts

| Class | Role |
|---|---|
| `PL_Class` | A placed FPGA object with named input and output pins |
| `RT_Class` | A routing wire with a length category (1, 2, 4, or 10) and parent/child wires |
| `GridNode` | A graph node typed as `SRC` (output pin), `INPUT` (input pin), or `WIRE` |
| `RoutingGraph` | Directed graph: `addNode`, `addEdge`, `getSuccessors` |
| `Converter` | Converts collections of `PL_Class`/`RT_Class` into a `RoutingGraph` |

### Pin-to-wire attachment (TODO)

The converter does **not** yet connect pin nodes to wire nodes because that
mapping is architecture-specific.  Stub methods are provided:

```cpp
Converter::attachOutputPinToWire(plId, pinName, wireId);
Converter::attachWireToInputPin(wireId, plId, pinName);
```

Implement these once the pin-to-wire mapping is available.
