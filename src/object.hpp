#pragma once

#include <memory>
#include <vector>

struct Position {
    int x = 0;
    int y = 0;

    bool operator==(const Position&) const = default;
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
class Object {
public:
    explicit Object(Position position) : position_(position) {}
    virtual ~Object() = default;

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

class Item : public Object {
public:
    using Object::Object;  // reuse the base class constructor
    char symbol() const override { return '!'; }
    Priority priority() const override { return Priority::Item; }
};

class Player : public Object {
public:
    using Object::Object;
    char symbol() const override { return '@'; }
    Priority priority() const override { return Priority::Player; }

    // Takes one step. Returns false if something blocks the way.
    bool move(Map& map, Direction direction);

    const std::vector<std::unique_ptr<Item>>& inventory() const { return inventory_; }

private:
    std::vector<std::unique_ptr<Item>> inventory_;  // the items being carried
};

class Enemy : public Object {
public:
    using Object::Object;
    char symbol() const override { return 'E'; }
    Priority priority() const override { return Priority::Enemy; }
};
