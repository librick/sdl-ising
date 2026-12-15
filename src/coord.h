#pragma once

#include <cstddef>

struct Coord {
    std::size_t x;
    std::size_t y;

    bool operator==(const Coord& other) const = default;
};
