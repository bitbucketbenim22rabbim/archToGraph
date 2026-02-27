#include "archToGraph/GridNode.hpp"
#include <utility>

namespace archToGraph {

// Pin constructor (SRC or INPUT)
GridNode::GridNode(std::size_t id, Kind kind,
                   std::string plId, std::string pinName)
    : id_(id)
    , kind_(kind)
    , plId_(std::move(plId))
    , pinName_(std::move(pinName))
    , wireLength_(0)
{}

// Wire constructor
GridNode::GridNode(std::size_t id,
                   std::string wireId, int wireLength)
    : id_(id)
    , kind_(Kind::WIRE)
    , wireId_(std::move(wireId))
    , wireLength_(wireLength)
{}

std::size_t        GridNode::getId()          const noexcept { return id_; }
GridNode::Kind     GridNode::getKind()         const noexcept { return kind_; }
const std::string& GridNode::getPlId()         const noexcept { return plId_; }
const std::string& GridNode::getPinName()      const noexcept { return pinName_; }
const std::string& GridNode::getWireId()       const noexcept { return wireId_; }
int                GridNode::getWireLength()   const noexcept { return wireLength_; }

} // namespace archToGraph
