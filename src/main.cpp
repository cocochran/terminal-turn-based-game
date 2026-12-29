#include <curses.h>

#include <clocale>
#include <iostream>
#include <memory>
#include <random>
#include <utility>

#include "game_objects/enemy.hpp"
#include "game_objects/exit.hpp"
#include "game_objects/item.hpp"
#include "game_objects/player.hpp"
#include "map_generation/map.hpp"
#include "ui/battle.hpp"
#include "ui/first_person_view.hpp"
#include "ui/keyboard.hpp"
#include "ui/menu.hpp"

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

// Shows the explored part of the floor from above. Each tile is two characters
// wide, because terminal characters are about twice as tall as they are wide.
void drawMap(const Map& map, const Player& player) {
    for (int y = 0; y < map.height(); ++y) {
        move(y, 0);  // curses takes the row first, then the column
        for (int x = 0; x < map.width(); ++x) {
            if (!map.isExplored({x, y})) {
                addstr("  ");
            } else if (const MapObject* object = map.objects().topAt({x, y})) {
                addch(object->symbol());
                addch(' ');
            } else {
                addstr(map.at({x, y}) == Tile::Wall ? "##" : ". ");
            }
        }
    }

    // The arrow goes in the second half of the player's tile.
    const Position p = player.position();
    mvaddch(p.y, p.x * 2 + 1, facingSymbol(player.facing()));
}

// Where the player starts on every floor.
constexpr Position kStart{1, 1};

// Builds a new floor with everything on it except the player.
Map makeFloor(std::mt19937& rng) {
    Map map = generateMap(31, 17, rng, 0.4);

    // Fixed places for now. Tiles with two odd coordinates are always floor.
    map.addObject(std::make_unique<Item>(Position{15, 7}, ItemType::Mead));
    map.addObject(std::make_unique<Item>(Position{5, 3}, ItemType::Mead));
    map.addObject(std::make_unique<Item>(Position{1, 7}, ItemType::Tobacco));
    map.addObject(std::make_unique<Item>(Position{9, 3}, ItemType::Helmet));
    map.addObject(std::make_unique<Item>(Position{13, 11}, ItemType::Breastplate));
    map.addObject(std::make_unique<Item>(Position{5, 13}, ItemType::Greaves));
    map.addObject(std::make_unique<Item>(Position{21, 5}, ItemType::Boots));
    map.addObject(std::make_unique<Item>(Position{9, 9}, ItemType::MinorHealthPotion));
    map.addObject(std::make_unique<Item>(Position{23, 13}, ItemType::MajorHealthPotion));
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
    const Stats baseStats{
        .strength = 5, .dexterity = 5, .lifeforce = 5, .mental = 5, .cunning = 5};
    auto newPlayer = std::make_unique<Player>(kStart, "Player", baseStats);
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
        player.look(map);

        erase();
        drawMap(map, player);

        // The first-person view goes to the right of the map.
        const int viewLeft = map.width() * 2 + 2;
        const bool viewFits = COLS >= viewLeft + kViewWidth;
        if (viewFits) {
            drawFirstPersonView(map, player, 0, viewLeft);
            drawCompass(player.facing(), kViewHeight + 1, viewLeft);
        }

        mvaddstr(map.height(), 0, "Forward: up or w. Turn: left/right or a, d. Menu: i. Quit: q.");
        mvprintw(map.height() + 1, 0, "Floor %d.  HP %d/%d", floor, player.health(),
                 player.maxHealth());
        if (blocked) mvaddstr(map.height() + 2, 0, "A wall blocks the way.");
        if (!viewFits) {
            mvprintw(map.height() + 3, 0, "Widen the window to %d columns for the 3D view.",
                     viewLeft + kViewWidth);
        }
        refresh();  // nothing appears on screen until this

        const int key = readKey();  // waits for a key
        if (key == 'q') break;

        const Position before = player.position();
        blocked = false;
        switch (key) {
            case 'w': case KEY_UP: blocked = !player.moveForward(map); break;
            case 'a': case KEY_LEFT: player.turnLeft(); break;
            case 's': case KEY_DOWN: blocked = !player.moveBackward(map); break;
            case 'd': case KEY_RIGHT: player.turnRight(); break;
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
                runBattle(player, *enemy, rng);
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
