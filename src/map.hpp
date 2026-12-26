#pragma once

#include <vector>

enum class Tile { Wall, Floor };

struct Position {
    int x = 0;
    int y = 0;

    bool operator == (const Position&) const;
};

// One floor of the dungeon: a grid of tiles. (0, 0) is the top left corner.
class Map {
public:
    // Every tile starts as a wall.
    Map(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }

    bool contains(Position p) const;
    Tile at(Position p) const;
    void set(Position p, Tile tile);

private:
    int index(Position p) const;

    int width_;
    int height_;
    std::vector<Tile> tiles_;  // stored row by row
};
