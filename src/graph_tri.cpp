#include "graph_tri.h"

#include <stdexcept>

GraphTri::GraphTri(std::size_t width, std::size_t height)
    : width_(width), height_(height), graph_(width * height) {
    if (width < 3 || height < 3) {
        throw std::invalid_argument("width and height must be at least 3");
    }
    for (std::size_t y = 0; y < height_; y++) {
        for (std::size_t x = 0; x < width_; x++) {
            const std::size_t x1 = (x + 1) % width_;
            const std::size_t y1 = (y + 1) % height_;
            const std::size_t id = toId(Coord{x, y});
            graph_.addUndirectedEdge(id, toId(Coord{x1, y}), 1.0);
            graph_.addUndirectedEdge(id, toId(Coord{x, y1}), 1.0);
            graph_.addUndirectedEdge(id, toId(Coord{x1, y1}), 1.0);
        }
    }
}

std::size_t GraphTri::width() const {
    return width_;
}

std::size_t GraphTri::height() const {
    return height_;
}

std::vector<Coord> GraphTri::neighbors(Coord c) const {
    std::vector<Coord> result;
    for (const Edge& e : graph_.neighbors(toId(c))) {
        result.push_back(toCoord(e.to));
    }
    return result;
}

std::size_t GraphTri::toId(Coord c) const {
    if (c.x >= width_ || c.y >= height_) {
        throw std::out_of_range("GraphTri::toId");
    }
    return c.x + c.y * width_;
}

Coord GraphTri::toCoord(std::size_t id) const {
    if (id >= width_ * height_) {
        throw std::out_of_range("GraphTri::toCoord");
    }
    return Coord{id % width_, id / width_};
}

const Graph& GraphTri::graph() const {
    return graph_;
}
