#include "map_generation/map.hpp"

#include <algorithm>
#include <array>
#include <utility>

#include "game_objects/enemy_group.hpp"
#include "game_objects/exit.hpp"

Map::Map(int width, int height)
    : width_(width),
      height_(height),
      tiles_(width * height, Tile::Wall),
      explored_(width * height, false),
      objects_(width, height) {}

bool Map::contains(Position p) const {
    return p.x >= 0 && p.x < width_ && p.y >= 0 && p.y < height_;
}

Tile Map::at(Position p) const {
    return tiles_.at(index(p));
}

void Map::set(Position p, Tile tile) {
    tiles_.at(index(p)) = tile;
}

bool Map::isExplored(Position p) const {
    return explored_.at(index(p));
}

void Map::explore(Position p) {
    explored_.at(index(p)) = true;
}

void Map::addObject(std::unique_ptr<MapObject> object) {
    objects_.add(std::move(object));
}

void Map::addObject(std::unique_ptr<MapObject> object, Position p) {
    object->position_ = p;
    objects_.add(std::move(object));
}

std::unique_ptr<MapObject> Map::removeObject(const MapObject& object) {
    return objects_.remove(object);
}

bool Map::moveObject(const MapObject& object, Position destination) {
    if (!contains(destination) || at(destination) == Tile::Wall) return false;

    std::unique_ptr<MapObject> moving = objects_.remove(object);
    if (!moving) return false;  // it isn't on this map

    moving->position_ = destination;
    objects_.add(std::move(moving));
    return true;
}

std::unique_ptr<Item> Map::takeItem(Position p) {
    for (const auto& object : objects_.at(p)) {
        // The cast gives nullptr if this object isn't an item.
        if (Item* item = dynamic_cast<Item*>(object.get())) {
            // The grid lets go of the item, and a new unique_ptr takes over.
            objects_.remove(*item).release();
            return std::unique_ptr<Item>(item);
        }
    }
    return nullptr;
}

EnemyGroup* Map::enemiesAt(Position p) {
    for (const auto& object : objects_.at(p)) {
        if (EnemyGroup* group = dynamic_cast<EnemyGroup*>(object.get())) return group;
    }
    return nullptr;
}

bool Map::hasEnemies() const {
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            for (const auto& object : objects_.at({x, y})) {
                if (dynamic_cast<const EnemyGroup*>(object.get())) return true;
            }
        }
    }
    return false;
}

bool Map::hasExit(Position p) const {
    for (const auto& object : objects_.at(p)) {
        if (dynamic_cast<const Exit*>(object.get())) return true;
    }
    return false;
}

Position Map::randomEmptyTile(std::mt19937& rng) const {
    std::vector<Position> empty;
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            const Position p{x, y};
            if (at(p) == Tile::Floor && objects_.at(p).empty()) empty.push_back(p);
        }
    }

    std::uniform_int_distribution<std::size_t> indexes(0, empty.size() - 1);
    return empty[indexes(rng)];
}

int Map::index(Position p) const {
    return p.y * width_ + p.x;
}

namespace {


// Corridors run through tiles with odd coordinates. The tiles between them are
// walls until we knock them through:
//
//   # # # # #
//   # . # . #     . = a corridor tile, at (1, 1) and (3, 1)
//   # # # # #

// Digs one long winding path. When it gets stuck, it backs up to the last place
// that still has somewhere to go, and branches off from there.
void carveCorridors(Map& map, std::mt19937& rng) {
    std::array<Position, 4> directions{{{0, -1}, {1, 0}, {0, 1}, {-1, 0}}};

    std::vector<Position> path{{1, 1}};
    map.set(path.back(), Tile::Floor);

    while (!path.empty()) {
        const Position current = path.back();
        bool moved = false;

        std::shuffle(directions.begin(), directions.end(), rng);
        for (const Position step : directions) {
            const Position between{current.x + step.x, current.y + step.y};
            const Position next{current.x + step.x * 2, current.y + step.y * 2};

            if (map.contains(next) && map.at(next) == Tile::Wall) {
                map.set(between, Tile::Floor);
                map.set(next, Tile::Floor);
                path.push_back(next);
                moved = true;
                break;
            }
        }

        if (!moved) path.pop_back();
    }
}

// Opens a few extra walls, so there is sometimes more than one way to go.
void addLoops(Map& map, std::mt19937& rng, double kLoopChance) {    
    // The chance of opening a wall between two corridors. Higher means more loops
    // and fewer dead ends.
    std::bernoulli_distribution opens(kLoopChance);

    for (int y = 1; y < map.height() - 1; ++y) {
        for (int x = 1; x < map.width() - 1; ++x) {
            // One odd and one even coordinate means a wall between corridors.
            const bool betweenCorridors = (x % 2) != (y % 2);
            if (betweenCorridors && opens(rng)) map.set({x, y}, Tile::Floor);
        }
    }
}

}  // namespace

Map generateMap(int width, int height, std::mt19937& rng, double kLoopChance) {
    Map map(width, height);
    carveCorridors(map, rng);
    addLoops(map, rng, kLoopChance);
    return map;
}
