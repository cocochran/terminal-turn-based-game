#pragma once

struct Position {
    int x = 0;
    int y = 0;

    bool operator==(const Position&) const = default;
};

// In clockwise order, which the turning functions below rely on.
enum class Direction { North, East, South, West };

inline Direction clockwise(Direction direction) {
    return static_cast<Direction>((static_cast<int>(direction) + 1) % 4);
}

inline Direction counterclockwise(Direction direction) {
    return static_cast<Direction>((static_cast<int>(direction) + 3) % 4);
}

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
enum class Priority { Exit, Item, Enemy, Player };

// The interface the map uses. Anything that can sit on a tile inherits from this,
// and the map knows nothing else about it.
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
