#include "node_map.h"

NodeMap::NodeMap(const Graph& graph, bool init)
    : values_(graph.size(), init) {
}

bool NodeMap::get(std::size_t id) const {
    return values_[id];
}

void NodeMap::set(std::size_t id, bool value) {
    values_[id] = value;
}
