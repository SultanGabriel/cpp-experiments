#pragma once

#include <cstdint>

enum class TileLayer : std::uint8_t {
    Regional,
    Local
};

struct TileGrid {
    TileLayer layer;
    int columns;
    int rows;

    // Activate this grid when camera distance from the globe centre is at
    // or below this value.
    float activationDistance;
};

struct TileKey {
    TileLayer layer;
    int x;
    int y;

    bool operator==(const TileKey&) const = default;
};

struct TileRequest {
    TileKey key;
    float priority;
};
