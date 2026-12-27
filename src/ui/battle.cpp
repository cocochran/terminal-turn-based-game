#include "ui/battle.hpp"

#include <curses.h>

#include <string>

#include "ui/keyboard.hpp"
#include "ui/menu.hpp"

namespace {

// Shows how much health is left without giving the exact number.
void drawHealthBar(const Fighter& fighter) {
    constexpr int kWidth = 20;
    const int max = fighter.maxHealth();
    // Rounds up, so the bar is only empty at zero health.
    const int filled = max > 0 ? (fighter.health() * kWidth + max - 1) / max : 0;

    addch('[');
    for (int i = 0; i < kWidth; ++i) addch(i < filled ? '#' : ' ');
    addch(']');
}

// Attacks, and returns a line describing it.
std::string strike(const Fighter& attacker, Fighter* target) {
    const int damage = attacker.attack(target);
    return attacker.name() + " hits " + target->name() + " for " +
           std::to_string(damage) + ".";
}

}  // namespace

void runBattle(Player& player, Fighter& enemy) {
    std::string playerLine;  // what each side did this round
    std::string enemyLine;

    while (true) {
        erase();
        mvaddstr(1, 2, "BATTLE");
        mvprintw(3, 2, "%s vs. %s", player.name().c_str(), enemy.name().c_str());
        mvprintw(5, 2, "%-10s HP %d/%d", player.name().c_str(), player.health(),
                 player.maxHealth());
        mvprintw(6, 2, "%-10s ", enemy.name().c_str());
        drawHealthBar(enemy);
        mvaddstr(8, 2, playerLine.c_str());
        mvaddstr(9, 2, enemyLine.c_str());

        const bool over = !player.isAlive() || !enemy.isAlive();
        if (over) {
            const Fighter& loser = player.isAlive() ? enemy : player;
            mvprintw(11, 2, "%s is defeated. Press Enter.", loser.name().c_str());
        } else {
            mvaddstr(11, 2, "Press a to attack, i for inventory, or Enter to leave.");
        }
        refresh();

        // Which code Enter sends depends on the terminal.
        const int key = readKey();
        if (key == '\n' || key == '\r' || key == KEY_ENTER) return;

        if (key == 'i') showMenu(player);

        if (key == 'a' && !over) {
            playerLine = strike(player, &enemy);
            enemyLine = enemy.isAlive() ? strike(enemy, &player) : "";
        }
    }
}
