#pragma once

#include <cstddef>
#include <vector>

struct Edge {
    std::size_t to;
    double weight;
};

class Graph {
public:
    explicit Graph(std::size_t nodeCount);

    std::size_t addNode();

    void addUndirectedEdge(std::size_t a, std::size_t b, double weight);

    const std::vector<Edge>& neighbors(std::size_t node) const;

    std::size_t size() const;

private:
    std::vector<std::vector<Edge>> adj_;
};
