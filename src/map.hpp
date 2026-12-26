#pragma once

#include <memory>
#include <random>
#include <vector>

#include "object_grid.hpp"

struct Position {
    int x = 0;
    int y = 0;

    bool operator == (const Position&) const;
};

enum class Direction { North, East, South, West };

// The tile one step away in the given direction. North is up, so y gets smaller.
inline Position neighbour(Position p, Direction direction) {
    switch (direction) {
        case Direction::North: return {p.x, p.y - 1};
        case Direction::East: return {p.x + 1, p.y};
        case Direction::South: return {p.x, p.y + 1};
        case Direction::West: return {p.x - 1, p.y};
    }
    return p;
}

class Map;

// Which object wins when several share a tile, from lowest to highest.
enum class Priority { Item, Enemy, Player };

// Anything that sits on a tile of the map. This is the base class: it holds what
// all objects share, and each kind of object below fills in the rest.
class MapObject {
public:
    explicit MapObject(Position position) : position_(position) {}
    virtual ~MapObject() = default;

    Position position() const { return position_; }

    // The character that stands for this object on the map.
    virtual char symbol() const = 0;

    virtual Priority priority() const = 0;

private:
    // Only the map may move objects, so an object's position always matches the
    // tile it is stored on.
    friend class Map;

    Position position_;
};

class Player : public MapObject {
public:
    using MapObject::MapObject;  // reuse the base class constructor
    char symbol() const override { return '@'; }
    Priority priority() const override { return Priority::Player; }

    // Takes one step. Returns false if something blocks the way.
    bool move(Map& map, Direction direction);
};

class Enemy : public MapObject {
public:
    using MapObject::MapObject;
    char symbol() const override { return 'E'; }
    Priority priority() const override { return Priority::Enemy; }
};

class Item : public MapObject {
public:
    using MapObject::MapObject;
    char symbol() const override { return '!'; }
    Priority priority() const override { return Priority::Item; }
};

enum class Tile { Wall, Floor };

// One floor of the dungeon: a grid of tiles, and the objects on them. (0, 0) is
// the top left corner.
class Map {
public:
    // Every tile starts as a wall.
    Map(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }

    bool contains(Position p) const;
    Tile at(Position p) const;
    void set(Position p, Tile tile);

    const ObjectGrid& objects() const { return objects_; }
    void addObject(std::unique_ptr<MapObject> object);

    // Moves an object to any floor tile. Returns false, and moves nothing, if the
    // destination is a wall or outside the map.
    bool moveObject(const MapObject& object, Position destination);

private:
    int index(Position p) const;

    int width_;
    int height_;
    std::vector<Tile> tiles_;  // stored row by row
    ObjectGrid objects_;
};

// Creates a floor of winding corridors where every open tile can be reached.
// Width and height must be odd numbers, so that walls fit between corridors.
Map generateMap(int width, int height, std::mt19937& rng, double kLoopChance);
