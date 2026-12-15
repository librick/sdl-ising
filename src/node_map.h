#pragma once

#include <cstddef>
#include <vector>

#include "graph.h"

class NodeMap {
public:
    NodeMap(const Graph& graph, bool init);

    bool get(std::size_t id) const;
    void set(std::size_t id, bool value);

private:
    std::vector<bool> values_;
};