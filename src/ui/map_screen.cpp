#include "ui/map_screen.hpp"

#include <curses.h>

#include <algorithm>
#include <string>

#include "ui/keyboard.hpp"

namespace {

// An arrow pointing the way the player is facing.
char facingSymbol(Direction direction) {
    switch (direction) {
        case Direction::North: return '^';
        case Direction::East: return '>';
        case Direction::South: return 'v';
        case Direction::West: return '<';
    }
    return '?';
}

// Draws one tile at the cursor. Each tile is two characters wide, because terminal
// characters are about twice as tall as they are wide.
void drawTile(const Map& map, Position tile) {
    if (!map.contains(tile) || !map.isExplored(tile)) {
        addstr("  ");
    } else if (const MapObject* object = map.objects().topAt(tile)) {
        addch(object->symbol());
        addch(' ');
    } else {
        addstr(map.at(tile) == Tile::Wall ? "##" : ". ");
    }
}

// Draws the whole map with its top left corner at the given place on the screen.
void drawMap(const Map& map, const Player& player, int top, int left) {
    for (int y = 0; y < map.height(); ++y) {
        move(top + y, left);  // curses takes the row first, then the column
        for (int x = 0; x < map.width(); ++x) drawTile(map, {x, y});
    }

    // The arrow goes in the second half of the player's tile.
    const Position p = player.position();
    mvaddch(top + p.y, left + p.x * 2 + 1, facingSymbol(player.facing()));
}

}  // namespace

void drawMiniMap(const Map& map, const Player& player, int top, int left) {
    const Position p = player.position();

    // How x and y change with one step ahead, and with one step to the right.
    const Position ahead = neighbour({0, 0}, player.facing());
    const Position right = neighbour({0, 0}, clockwise(player.facing()));

    const std::string edge = "+" + std::string(kMiniMapWidth - 2, '-') + "+";
    mvaddstr(top, left, edge.c_str());

    // Start with the row furthest ahead, and end with the one furthest behind.
    int line = top + 1;
    for (int a = kMiniMapReach; a >= -kMiniMapReach; --a) {
        mvaddch(line, left, '|');
        for (int r = -kMiniMapReach; r <= kMiniMapReach; ++r) {
            drawTile(map, {p.x + ahead.x * a + right.x * r, p.y + ahead.y * a + right.y * r});
        }
        addch('|');
        ++line;
    }
    mvaddstr(line, left, edge.c_str());

    // The player is in the middle, and always faces up.
    mvaddch(top + 1 + kMiniMapReach, left + 1 + kMiniMapReach * 2 + 1, '^');
}

void showMap(const Map& map, const Player& player) {
    do {
        erase();
        mvaddstr(0, 2, "MAP");
        drawMap(map, player, std::max(0, (LINES - map.height()) / 2),
                std::max(0, (COLS - map.width() * 2) / 2));
        mvaddstr(LINES - 1, 2, "m: close");
        refresh();
    } while (readKey() != 'm');
}
