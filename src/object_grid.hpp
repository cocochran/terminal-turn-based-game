#pragma once

#include <memory>
#include <vector>

// Defined in map.hpp, which includes this file.
class MapObject;
struct Position;

// The objects on one tile. It grows and shrinks as they come and go.
using TileObjects = std::vector<std::unique_ptr<MapObject>>;

// Keeps track of which objects are on which tile of the map.
class ObjectGrid {
public:
    ObjectGrid(int width, int height);

    // Puts an object on the tile at its own position.
    void add(std::unique_ptr<MapObject> object);

    // Takes an object off its tile and hands it to the caller. Returns nullptr
    // if it isn't in the grid.
    std::unique_ptr<MapObject> remove(const MapObject& object);

    // Everything on this tile, in no particular order.
    const TileObjects& at(Position p) const;

    // The object with the highest priority on this tile, or nullptr if it's empty.
    const MapObject* topAt(Position p) const;

private:
    int index(Position p) const;

    int width_;
    std::vector<TileObjects> tiles_;  // one list per tile, stored row by row
};
