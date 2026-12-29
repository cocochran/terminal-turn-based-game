#include "ui/first_person_view.hpp"

#include <curses.h>

#include <string>

namespace {

// How many tiles ahead to draw. Anything further is dark. The tables below need one
// more entry than this.
constexpr int kDepth = kSightDistance;

// Walls look smaller the further away they are. These say how far a wall's edges
// are from the edges of the view, at a distance of 0, 1, 2, 3 and 4 tiles:
//
//   +-----------+
//   | \       / |     The outer box is distance 0, and the inner one distance 1.
//   |  +-----+  |     A side wall is the slanted part between two boxes, and a
//   |  |     |  |     wall straight ahead fills the inner box.
//   |  +-----+  |
//   | /       \ |
//   +-----------+
constexpr int kInsetX[kDepth + 1] = {0, 6, 11, 14, 16};
constexpr int kInsetY[kDepth + 1] = {0, 3, 5, 6, 7};

// Walls also get fainter with distance.
const char* const kShades[kDepth + 1] = {"▓", "▒", "░", "░", "·"};

bool isWall(const Map& map, Position p) {
    return map.at(p) == Tile::Wall;
}

std::string directionName(Direction direction) {
    switch (direction) {
        case Direction::North: return "North";
        case Direction::East: return "East";
        case Direction::South: return "South";
        case Direction::West: return "West";
    }
    return "?";
}

}  // namespace

void drawCompass(Direction facing, int top, int left) {
    const std::string name = directionName(facing);
    const int nameWidth = static_cast<int>(name.size());
    mvaddstr(top, left + (kViewWidth - nameWidth) / 2, name.c_str());

    // Only the first letter for the sides: N, E, S or W.
    mvprintw(top, left + 6, "< %c", directionName(counterclockwise(facing))[0]);
    mvprintw(top, left + kViewWidth - 9, "%c >", directionName(clockwise(facing))[0]);
}

void drawFirstPersonView(const Map& map, const Player& player, int top, int left) {
    const Direction ahead = player.facing();

    // Draws one column of a wall. It starts and ends equally far from the top and
    // the bottom of the view.
    const auto drawColumn = [&](int x, int inset, const char* character) {
        for (int y = inset; y < kViewHeight - inset; ++y) {
            mvaddstr(top + y, left + x, character);
        }
    };

    // Draws what is on one side of a tile that is this many steps away.
    const auto drawSide = [&](Position tile, int distance, bool rightSide) {
        const Position beside =
            neighbour(tile, rightSide ? clockwise(ahead) : counterclockwise(ahead));
        const bool passage = !isWall(map, beside);

        // In a side passage we can only see the wall at its far side, if any.
        if (passage && !isWall(map, neighbour(beside, ahead))) return;

        const int nearX = kInsetX[distance];
        const int farX = kInsetX[distance + 1];
        const int nearY = kInsetY[distance];
        const int farY = kInsetY[distance + 1];
        for (int x = nearX; x < farX; ++x) {
            // A side wall slants from the near box to the far one. The wall at the
            // far side of a passage is flat.
            const int slant = nearY + (x - nearX) * (farY - nearY) / (farX - nearX);
            const bool corner = x == farX - 1;
            const char* shade = kShades[passage ? distance + 1 : distance];
            drawColumn(rightSide ? kViewWidth - 1 - x : x, passage ? farY : slant,
                       corner ? "│" : shade);
        }
    };

    Position tile = player.position();
    for (int distance = 0; distance < kDepth; ++distance) {
        drawSide(tile, distance, false);
        drawSide(tile, distance, true);

        // Things on the floor. The player's own tile is under their feet.
        const MapObject* object = map.objects().topAt(tile);
        if (object && distance > 0) {
            mvaddch(top + kViewHeight - 1 - kInsetY[distance], left + kViewWidth / 2,
                    object->symbol());
        }

        tile = neighbour(tile, ahead);
        if (isWall(map, tile)) {
            const int next = distance + 1;
            for (int x = kInsetX[next]; x < kViewWidth - kInsetX[next]; ++x) {
                drawColumn(x, kInsetY[next], kShades[next]);
            }
            return;  // nothing can be seen behind it
        }
    }
}
