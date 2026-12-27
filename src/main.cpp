#include <curses.h>

#include <memory>
#include <random>
#include <utility>

#include "enemy.hpp"
#include "item.hpp"
#include "map.hpp"
#include "player.hpp"

// Shows the whole floor from above. Each tile is two characters wide, because
// terminal characters are about twice as tall as they are wide.
void drawMap(const Map& map) {
    for (int y = 0; y < map.height(); ++y) {
        move(y, 0);  // curses takes the row first, then the column
        for (int x = 0; x < map.width(); ++x) {
            if (const MapObject* object = map.objects().topAt({x, y})) {
                addch(object->symbol());
                addch(' ');
            } else {
                addstr(map.at({x, y}) == Tile::Wall ? "##" : "  ");
            }
        }
    }
}

int main() {
    std::mt19937 rng(std::random_device{}());
    Map map = generateMap(31, 17, rng, 0.08);

    // Fixed places for now. Tiles with two odd coordinates are always floor.
    map.addObject(std::make_unique<Item>(Position{15, 7}, ItemType::Mead));
    map.addObject(std::make_unique<Item>(Position{5, 3}, ItemType::Mead));
    map.addObject(std::make_unique<Item>(Position{1, 7}, ItemType::Tobacco));
    map.addObject(std::make_unique<Wolf>(Position{29, 1}));
    map.addObject(std::make_unique<Goblin>(Position{29, 15}));

    // The map owns the player. We keep a reference so we can tell it to move.
    auto newPlayer = std::make_unique<Player>(Position{1, 1}, "Player");
    Player& player = *newPlayer;
    map.addObject(std::move(newPlayer));

    initscr();             // take over the terminal
    cbreak();              // get each key right away, without waiting for Enter
    noecho();              // don't show the keys being typed
    keypad(stdscr, TRUE);  // report arrow keys as KEY_UP and so on
    curs_set(0);           // hide the cursor

    bool blocked = false;
    while (true) {
        erase();
        drawMap(map);
        mvaddstr(map.height(), 0, "Move with the arrow keys or w, a, s, d. Quit with q.");
        mvaddstr(map.height() + 1, 0, "Carrying:");
        for (const auto& [type, count] : player.inventory()) {
            printw(" %s x%d", itemName(type), count);
        }
        if (blocked) mvaddstr(map.height() + 2, 0, "A wall blocks the way.");
        refresh();  // nothing appears on screen until this

        const int key = getch();  // waits for a key
        if (key == 'q') break;

        blocked = false;
        switch (key) {
            case 'w': case KEY_UP: blocked = !player.move(map, Direction::North); break;
            case 'a': case KEY_LEFT: blocked = !player.move(map, Direction::West); break;
            case 's': case KEY_DOWN: blocked = !player.move(map, Direction::South); break;
            case 'd': case KEY_RIGHT: blocked = !player.move(map, Direction::East); break;
        }

        // Pick up everything on the player's tile.
        while (std::unique_ptr<Item> item = map.takeItem(player.position())) {
            player.add_to_inventory(*item);
        }
    }

    endwin();  // give the terminal back
}
