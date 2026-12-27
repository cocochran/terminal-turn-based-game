#include <curses.h>

#include <clocale>
#include <iostream>
#include <memory>
#include <random>
#include <utility>

#include "battle.hpp"
#include "enemy.hpp"
#include "exit.hpp"
#include "item.hpp"
#include "keyboard.hpp"
#include "map.hpp"
#include "menu.hpp"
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

// Where the player starts on every floor.
constexpr Position kStart{1, 1};

// Builds a new floor with everything on it except the player.
Map makeFloor(std::mt19937& rng) {
    Map map = generateMap(31, 17, rng, 0.08);

    // Fixed places for now. Tiles with two odd coordinates are always floor.
    map.addObject(std::make_unique<Item>(Position{15, 7}, ItemType::Mead));
    map.addObject(std::make_unique<Item>(Position{5, 3}, ItemType::Mead));
    map.addObject(std::make_unique<Item>(Position{1, 7}, ItemType::Tobacco));
    map.addObject(std::make_unique<Item>(Position{9, 3}, ItemType::Helmet));
    map.addObject(std::make_unique<Item>(Position{13, 11}, ItemType::Breastplate));
    map.addObject(std::make_unique<Item>(Position{5, 13}, ItemType::Greaves));
    map.addObject(std::make_unique<Item>(Position{21, 5}, ItemType::Boots));
    map.addObject(std::make_unique<Wolf>(Position{29, 1}));
    map.addObject(std::make_unique<Goblin>(Position{29, 15}));
    map.addObject(std::make_unique<Exit>(Position{29, 9}));

    return map;
}

int main() {
    std::mt19937 rng(std::random_device{}());
    Map map = makeFloor(rng);
    int floor = 1;

    // The map owns the player. We keep a reference so we can tell it to move.
    auto newPlayer = std::make_unique<Player>(kStart, "Player", Stats{.strength = 5, .lifeforce = 5});
    Player& player = *newPlayer;
    map.addObject(std::move(newPlayer));

    std::setlocale(LC_ALL, "");  // ncurses needs this to draw non-ASCII characters
    initscr();             // take over the terminal
    cbreak();              // get each key right away, without waiting for Enter
    noecho();              // don't show the keys being typed
    keypad(stdscr, TRUE);  // report arrow keys as KEY_UP and so on
    curs_set(0);           // hide the cursor

    bool blocked = false;
    while (true) {
        erase();
        drawMap(map);
        mvaddstr(map.height(), 0, "Move with the arrow keys or w, a, s, d. Inventory: i. Quit: q.");
        mvprintw(map.height() + 1, 0, "Floor %d.", floor);
        if (blocked) mvaddstr(map.height() + 2, 0, "A wall blocks the way.");
        refresh();  // nothing appears on screen until this

        const int key = readKey();  // waits for a key
        if (key == 'q') break;

        const Position before = player.position();
        blocked = false;
        switch (key) {
            case 'w': case KEY_UP: blocked = !player.move(map, Direction::North); break;
            case 'a': case KEY_LEFT: blocked = !player.move(map, Direction::West); break;
            case 's': case KEY_DOWN: blocked = !player.move(map, Direction::South); break;
            case 'd': case KEY_RIGHT: blocked = !player.move(map, Direction::East); break;
            case 'i': showMenu(player); break;
        }

        // Pick up everything on the player's tile.
        while (std::unique_ptr<Item> item = map.takeItem(player.position())) {
            player.add_to_inventory(*item);
        }

        // Only a step starts a battle. Otherwise bumping into a wall while still on
        // the enemy's tile would start it again.
        if (player.position() != before) {
            if (Enemy* enemy = map.enemyAt(player.position())) {
                runBattle(player, *enemy);
                if (!player.isAlive()) break;  // game over
                if (!enemy->isAlive()) map.removeObject(*enemy);
            }
        }

        // Take the player off this floor before replacing it, because a map
        // destroys everything still on it.
        if (map.hasExit(player.position())) {
            std::unique_ptr<MapObject> traveller = map.removeObject(player);
            map = makeFloor(rng);
            map.addObject(std::move(traveller), kStart);
            ++floor;
        }
    }

    endwin();  // give the terminal back
    if (!player.isAlive()) std::cout << "You died on floor " << floor << ".\n";
}
