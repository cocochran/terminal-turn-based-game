#pragma once

#include "map.hpp"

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
    Position position_;
};

class Player : public MapObject {
public:
    using MapObject::MapObject;  // reuse the base class constructor
    char symbol() const override { return '@'; }
    Priority priority() const override { return Priority::Player; }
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
