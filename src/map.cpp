#include "map.hpp"

Map::Map(int width, int height)
    : width_(width), height_(height), tiles_(width * height, Tile::Wall) {}

bool Map::contains(Position p) const {
    return p.x >= 0 && p.x < width_ && p.y >= 0 && p.y < height_;
}

Tile Map::at(Position p) const {
    return tiles_.at(index(p));
}

void Map::set(Position p, Tile tile) {
    tiles_.at(index(p)) = tile;
}

int Map::index(Position p) const {
    return p.y * width_ + p.x;
}
