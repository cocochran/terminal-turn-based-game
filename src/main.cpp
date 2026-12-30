#include <curses.h>

#include <algorithm>
#include <clocale>
#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <utility>

#include "game_objects/enemy.hpp"
#include "game_objects/enemy_group.hpp"
#include "game_objects/exit.hpp"
#include "game_objects/group.hpp"
#include "game_objects/item.hpp"
#include "game_objects/player.hpp"
#include "map_generation/map.hpp"
#include "ui/battle.hpp"
#include "ui/first_person_view.hpp"
#include "ui/keyboard.hpp"
#include "ui/map_screen.hpp"
#include "ui/menu.hpp"

// Where the player starts on every floor.
constexpr Position kStart{1, 1};

// The most enemies that can be in one group on this floor.
int maxGroupSize(int floor) {
    if (floor <= 2) return 1;
    if (floor <= 5) return 2;
    if (floor <= 8) return 3;
    return 4;
}

// Makes a group of one kind of enemy, with a random size that suits the floor.
template <typename Kind>
std::unique_ptr<EnemyGroup> makeGroup(Position position, int floor, std::mt19937& rng) {
    std::uniform_int_distribution<int> sizes(1, maxGroupSize(floor));
    const int size = sizes(rng);

    auto group = std::make_unique<EnemyGroup>(position, std::make_unique<Kind>());
    for (int i = 1; i < size; ++i) group->addEnemy(std::make_unique<Kind>());
    return group;
}

// Builds a new floor with everything on it except the player and the exit. The exit
// only appears once every enemy is dead.
Map makeFloor(int floor, std::mt19937& rng) {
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
    map.addObject(makeGroup<Wolf>({29, 1}, floor, rng));
    map.addObject(makeGroup<Goblin>({29, 15}, floor, rng));

    return map;
}

int main() {
    std::mt19937 rng(std::random_device{}());
    int floor = 1;
    Map map = makeFloor(floor, rng);

    // The map owns the player. We keep a reference so we can tell it to move.
    const Stats baseStats{
        .strength = 5, .dexterity = 5, .lifeforce = 5, .mental = 5, .cunning = 5};
    auto newPlayer = std::make_unique<Player>(kStart, "Player", baseStats);
    Player& player = *newPlayer;
    map.addObject(std::move(newPlayer));

    Group party;  // companions will join this too
    party.add(&player);

    std::setlocale(LC_ALL, "");  // ncurses needs this to draw non-ASCII characters
    initscr();             // take over the terminal
    cbreak();              // get each key right away, without waiting for Enter
    noecho();              // don't show the keys being typed
    keypad(stdscr, TRUE);  // report arrow keys as KEY_UP and so on
    curs_set(0);           // hide the cursor

    std::string message;  // shown under the view until the next key
    while (true) {
        player.look(map);

        erase();

        // The view goes in the middle, with room below it for the lines of text.
        const int top = std::max(0, (LINES - kViewHeight - 7) / 2);
        const int left = std::max(0, (COLS - kViewWidth) / 2);
        drawFirstPersonView(map, player, top, left);
        drawCompass(player.facing(), top + kViewHeight + 1, left);
        drawMiniMap(map, player, top, left + kViewWidth + 3);
        const int messageWidth = static_cast<int>(message.size());
        mvaddstr(top + kViewHeight + 3, std::max(0, (COLS - messageWidth) / 2),
                 message.c_str());

        mvprintw(LINES - 1, 2, "Floor %d  HP %d/%d", floor, player.health(),
                 player.maxHealth());
        const std::string help = "Arrow keys: move   m: map   i: menu   q: quit";
        mvaddstr(LINES - 1, std::max(0, COLS - static_cast<int>(help.size()) - 2),
                 help.c_str());
        refresh();  // nothing appears on screen until this

        const int key = readKey();  // waits for a key
        if (key == 'q') break;

        const Position before = player.position();
        bool blocked = false;
        switch (key) {
            case 'w': case KEY_UP: blocked = !player.moveForward(map); break;
            case 'a': case KEY_LEFT: player.turnLeft(); break;
            case 's': case KEY_DOWN: blocked = !player.moveBackward(map); break;
            case 'd': case KEY_RIGHT: player.turnRight(); break;
            case 'i': showMenu(player); break;
            case 'm': showMap(map, player); break;
        }
        message = blocked ? "A wall blocks the way." : "";

        // Pick up everything on the player's tile.
        while (std::unique_ptr<Item> item = map.takeItem(player.position())) {
            player.add_to_inventory(*item);
            message = "You found " + static_cast<std::string>(itemName(item->type())) + "!";
        }

        // Only a step starts a battle. Otherwise bumping into a wall while still on
        // the enemies' tile would start it again.
        if (player.position() != before) {
            if (EnemyGroup* enemies = map.enemiesAt(player.position())) {
                runBattle(player, party, *enemies, rng);
                if (!player.isAlive()) break;  // game over
                if (!enemies->isAlive()) {
                    map.removeObject(*enemies);
                    if (!map.hasEnemies()) {
                        map.addObject(std::make_unique<Exit>(map.randomEmptyTile(rng)));
                        message = "All enemies are dead. An exit has opened!";
                    }
                }
            }
        }

        // Take the player off this floor before replacing it, because a map
        // destroys everything still on it.
        if (map.hasExit(player.position())) {
            std::unique_ptr<MapObject> traveller = map.removeObject(player);
            ++floor;
            map = makeFloor(floor, rng);
            map.addObject(std::move(traveller), kStart);
        }
    }

    endwin();  // give the terminal back
    if (!player.isAlive()) std::cout << "You died on floor " << floor << ".\n";
}
