#include "graph.h"

Graph::Graph(std::size_t nodeCount)
    : adj_(nodeCount) {
}

std::size_t Graph::addNode() {
    adj_.emplace_back();
    return adj_.size() - 1;
}

void Graph::addUndirectedEdge(std::size_t a, std::size_t b, double weight) {
    adj_[a].push_back(Edge{b, weight});
    adj_[b].push_back(Edge{a, weight});
}

const std::vector<Edge>& Graph::neighbors(std::size_t node) const {
    return adj_[node];
}

std::size_t Graph::size() const {
    return adj_.size();
}
