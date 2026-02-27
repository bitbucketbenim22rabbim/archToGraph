#include "archToGraph/RT_Class.hpp"
#include <utility>

namespace archToGraph {

RT_Class::RT_Class(std::string wireId, Length length)
    : wireId_(std::move(wireId))
    , length_(length)
{}

const std::string& RT_Class::getWireId() const noexcept       { return wireId_; }
RT_Class::Length   RT_Class::getLength()  const noexcept       { return length_; }
int                RT_Class::getLengthValue() const noexcept   { return static_cast<int>(length_); }

const std::vector<std::string>& RT_Class::getParents()  const noexcept { return parents_; }
const std::vector<std::string>& RT_Class::getChildren() const noexcept { return children_; }

void RT_Class::addParent(std::string parentId) { parents_.push_back(std::move(parentId)); }
void RT_Class::addChild(std::string childId)   { children_.push_back(std::move(childId)); }

} // namespace archToGraph
