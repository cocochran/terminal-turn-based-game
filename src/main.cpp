#include <iostream>
#include <memory>
#include <random>

#include "map_generator.hpp"
#include "object_grid.hpp"

// Shows the whole floor from above. Each tile is two characters wide, because
// terminal characters are about twice as tall as they are wide.
void printMap(const Map& map, const ObjectGrid& objects) {
    for (int y = 0; y < map.height(); ++y) {
        for (int x = 0; x < map.width(); ++x) {
            if (const MapObject* object = objects.topAt({x, y})) {
                std::cout << object->symbol() << ' ';
            } else {
                std::cout << (map.at({x, y}) == Tile::Wall ? "##" : "  ");
            }
        }
        std::cout << '\n';
    }
}

int main() {
    std::mt19937 rng(std::random_device{}());
    const Map map = generateMap(31, 17, rng, 0.08);

    // Fixed places for now. Tiles with two odd coordinates are always floor.
    ObjectGrid objects(map.width(), map.height());
    objects.add(std::make_unique<Player>(Position{1, 1}));
    objects.add(std::make_unique<Item>(Position{15, 7}));
    objects.add(std::make_unique<Enemy>(Position{29, 15}));

    printMap(map, objects);
}
