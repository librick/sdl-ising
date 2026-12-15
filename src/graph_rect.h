#pragma once

#include <cstddef>
#include <vector>

#include "coord.h"
#include "graph.h"

/**
 *  +-------+-------+-------+
 *  |       |       |       |
 *  |       |       |       |
 *  |       |       |       |
 *  +-------+-------+-------+
 *  |       |       |       |
 *  |       |       |       |
 *  |       |       |       |
 *  +-------+-------+-------+
 *  |       |       |       |
 *  |       |       |       |
 *  |       |       |       |
 *  +-------+-------+-------+
 */
class GraphRect {
public:
    GraphRect(std::size_t width, std::size_t height);

    std::size_t width() const;
    std::size_t height() const;

    std::vector<Coord> neighbors(Coord c) const;

    std::size_t toId(Coord c) const;
    Coord toCoord(std::size_t id) const;
    const Graph& graph() const;

private:
    std::size_t width_;
    std::size_t height_;
    Graph graph_;
};
