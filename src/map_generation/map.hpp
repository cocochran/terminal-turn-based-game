#pragma once

#include <memory>
#include <random>
#include <vector>

#include "game_objects/item.hpp"
#include "game_objects/map_object.hpp"
#include "map_generation/object_grid.hpp"

class EnemyGroup;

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

    // Which tiles the player has seen so far. A new floor starts with none.
    bool isExplored(Position p) const;
    void explore(Position p);

    const ObjectGrid& objects() const { return objects_; }
    void addObject(std::unique_ptr<MapObject> object);

    // The same, but puts the object on the given tile first.
    void addObject(std::unique_ptr<MapObject> object, Position p);

    // Takes an object off the map and hands it to the caller. Returns nullptr if
    // it isn't on this map.
    std::unique_ptr<MapObject> removeObject(const MapObject& object);

    // Moves an object to any floor tile. Returns false, and moves nothing, if the
    // destination is a wall or outside the map.
    bool moveObject(const MapObject& object, Position destination);

    // Takes one item off this tile and hands it to the caller. Returns nullptr if
    // there are none.
    std::unique_ptr<Item> takeItem(Position p);

    // The enemies on this tile, or nullptr if there are none. They stay on the map.
    EnemyGroup* enemiesAt(Position p);

    // Whether there are any enemies left on the whole floor.
    bool hasEnemies() const;

    // Whether there is an exit on this tile.
    bool hasExit(Position p) const;

    // Picks a random floor tile with nothing on it, not even the player.
    Position randomEmptyTile(std::mt19937& rng) const;

private:
    int index(Position p) const;

    int width_;
    int height_;
    std::vector<Tile> tiles_;  // stored row by row
    std::vector<bool> explored_;  // one per tile, in the same order
    ObjectGrid objects_;
};

// Creates a floor of winding corridors where every open tile can be reached.
// Width and height must be odd numbers, so that walls fit between corridors.
Map generateMap(int width, int height, std::mt19937& rng, double kLoopChance);
