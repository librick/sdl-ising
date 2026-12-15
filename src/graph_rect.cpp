#include "graph_rect.h"

#include <stdexcept>

GraphRect::GraphRect(std::size_t width, std::size_t height)
    : width_(width), height_(height), graph_(width * height) {
    if (width < 3 || height < 3) {
        throw std::invalid_argument("width and height must be at least 3");
    }
    for (std::size_t y = 0; y < height_; y++) {
        for (std::size_t x = 0; x < width_; x++) {
            const std::size_t id = toId(Coord{x, y});
            const std::size_t rightId = toId(Coord{(x + 1) % width_, y});
            const std::size_t downId = toId(Coord{x, (y + 1) % height_});
            graph_.addUndirectedEdge(id, rightId, 1.0);
            graph_.addUndirectedEdge(id, downId, 1.0);
        }
    }
}

std::size_t GraphRect::width() const {
    return width_;
}

std::size_t GraphRect::height() const {
    return height_;
}

std::vector<Coord> GraphRect::neighbors(Coord c) const {
    std::vector<Coord> result;
    for (const Edge& e : graph_.neighbors(toId(c))) {
        result.push_back(toCoord(e.to));
    }
    return result;
}

std::size_t GraphRect::toId(Coord c) const {
    if (c.x >= width_ || c.y >= height_) {
        throw std::out_of_range("GraphRect::toId");
    }
    return c.y * width_ + c.x;
}

Coord GraphRect::toCoord(std::size_t id) const {
    if (id >= width_ * height_) {
        throw std::out_of_range("GraphRect::toCoord");
    }
    return Coord{id % width_, id / width_};
}

const Graph& GraphRect::graph() const {
    return graph_;
}