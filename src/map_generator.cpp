#include "map_generator.hpp"

#include <algorithm>
#include <array>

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
