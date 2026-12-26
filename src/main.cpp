#include <iostream>
#include <memory>
#include <random>
#include <utility>

#include "map.hpp"

// Shows the whole floor from above. Each tile is two characters wide, because
// terminal characters are about twice as tall as they are wide.
void printMap(const Map& map) {
    for (int y = 0; y < map.height(); ++y) {
        for (int x = 0; x < map.width(); ++x) {
            if (const MapObject* object = map.objects().topAt({x, y})) {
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
    Map map = generateMap(31, 17, rng, 0.08);

    // Fixed places for now. Tiles with two odd coordinates are always floor.
    map.addObject(std::make_unique<Item>(Position{15, 7}));
    map.addObject(std::make_unique<Enemy>(Position{29, 15}));

    // The map owns the player. We keep a reference so we can tell it to move.
    auto newPlayer = std::make_unique<Player>(Position{1, 1});
    Player& player = *newPlayer;
    map.addObject(std::move(newPlayer));

    printMap(map);
    std::cout << "Move with w, a, s, d and Enter. Quit with q.\n";

    char key = ' ';
    while (std::cin >> key && key != 'q') {
        bool moved = false;
        switch (key) {
            case 'w': moved = player.move(map, Direction::North); break;
            case 'a': moved = player.move(map, Direction::West); break;
            case 's': moved = player.move(map, Direction::South); break;
            case 'd': moved = player.move(map, Direction::East); break;
            default: std::cout << "Use w, a, s, d or q.\n"; continue;
        }
        printMap(map);
        if (!moved) std::cout << "A wall blocks the way.\n";
    }
}
