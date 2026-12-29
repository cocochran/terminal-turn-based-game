#include "ui/battle.hpp"

#include <curses.h>

#include <algorithm>
#include <optional>
#include <queue>
#include <string>
#include <vector>

#include "game_objects/action.hpp"
#include "ui/keyboard.hpp"
#include "ui/menu.hpp"

namespace {

constexpr int kBarWidth = 16;  // four of these fit side by side in 80 columns

// Shows how much health is left without giving the exact number.
void drawHealthBar(const Fighter& fighter) {
    const int max = fighter.maxHealth();
    // Rounds up, so the bar is only empty at zero health.
    const int filled = max > 0 ? (fighter.health() * kBarWidth + max - 1) / max : 0;

    addch('[');
    for (int i = 0; i < kBarWidth; ++i) addch(i < filled ? '#' : ' ');
    addch(']');
}

// Writes text with its middle at the given column.
void drawCentred(int row, int middle, const std::string& text) {
    mvaddstr(row, std::max(0, middle - static_cast<int>(text.size()) / 2), text.c_str());
}

// Splits the screen into equal columns, one per enemy, and puts each enemy in the
// middle of its own. That keeps them symmetrical however many there are.
void drawEnemies(const std::vector<const Fighter*>& enemies) {
    const int count = static_cast<int>(enemies.size());
    const int row = (LINES - 10) / 2;  // halfway down the space above the log

    for (int i = 0; i < count; ++i) {
        const int middle = COLS * (2 * i + 1) / (2 * count);
        drawCentred(row - 1, middle, enemies[i]->name());
        move(row, std::max(0, middle - (kBarWidth + 2) / 2));  // + 2 for the brackets
        drawHealthBar(*enemies[i]);
    }
}

// The log holds what happened in the last round, one line per action.
void drawBattle(const Player& player, const std::vector<const Fighter*>& enemies,
                const std::vector<std::string>& log, const std::string& message) {
    erase();
    mvaddstr(1, 2, "BATTLE");
    drawEnemies(enemies);

    int row = LINES - 10;
    for (const std::string& line : log) drawCentred(row++, COLS / 2, line);
    drawCentred(LINES - 7, COLS / 2, message);

    mvprintw(LINES - 1, 2, "%s  HP %d/%d", player.name().c_str(), player.health(),
             player.maxHealth());
}

// Which code Enter sends depends on the terminal.
bool isEnter(int key) { return key == '\n' || key == '\r' || key == KEY_ENTER; }

// The buttons along the bottom of the screen, from left to right.
enum Button { kAttack, kAction, kItem, kGuard, kButtonCount };
constexpr const char* kButtonLabels[kButtonCount] = {"ATTACK", "ACTION", "ITEM", "GUARD"};

// Draws the buttons centred, with the selected one in reversed colours.
void drawButtons(int selected) {
    constexpr int kWidth = 14;
    constexpr int kGap = 3;
    constexpr int kTotal = kButtonCount * kWidth + (kButtonCount - 1) * kGap;
    const int top = LINES - 5;
    const int left = std::max(0, (COLS - kTotal) / 2);

    for (int i = 0; i < kButtonCount; ++i) {
        const int x = left + i * (kWidth + kGap);
        if (i == selected) attron(A_REVERSE);
        mvaddstr(top, x, "+------------+");
        mvprintw(top + 1, x, "| %c %-8s |", i == selected ? '>' : ' ', kButtonLabels[i]);
        mvaddstr(top + 2, x, "+------------+");
        if (i == selected) attroff(A_REVERSE);
    }

    // On the right, because the player's health is in the left corner.
    const std::string help = "Left/right: choose   Enter: confirm   x: leave (debug)";
    mvaddstr(LINES - 1, std::max(0, COLS - static_cast<int>(help.size()) - 2), help.c_str());
}

// Waits for the player to choose an action. Returns nothing if they leave instead.
// The selected button is remembered from one round to the next.
std::optional<Action> choosePlayerAction(Player& player, Fighter& enemy,
                                         const std::vector<std::string>& log,
                                         int& selected) {
    std::string message;
    while (true) {
        drawBattle(player, {&enemy}, log, message);
        drawButtons(selected);
        refresh();

        const int key = readKey();
        message.clear();
        if (key == 'x') return std::nullopt;
        if (key == KEY_LEFT || key == 'a') selected = std::max(selected - 1, 0);
        if (key == KEY_RIGHT || key == 'd') {
            selected = std::min(selected + 1, kButtonCount - 1);
        }
        if (!isEnter(key)) continue;

        switch (selected) {
            case kAttack: return Action{ActionType::Attack, &player, &enemy};
            case kItem:
                if (const std::optional<ItemType> potion = showBattleMenu(player)) {
                    return Action{ActionType::Drink, &player, &player, *potion};
                }
                break;
            // These two don't do anything yet, so they don't use the turn.
            case kAction: message = "There is nothing else to do here yet."; break;
            case kGuard: message = "You can't guard yet."; break;
        }
    }
}

// Puts the actions in a queue, those of the fastest fighters first.
std::queue<Action> makeQueue(const std::vector<Action>& actions, std::mt19937& rng) {
    // Added to dexterity each round, so a slightly slower fighter sometimes goes
    // first. A lead of 3 or more dexterity is always safe.
    std::uniform_real_distribution<double> swing(-1.5, 1.5);

    struct Turn {
        double speed;
        Action action;
    };
    std::vector<Turn> turns;
    for (const Action& action : actions) {
        turns.push_back({action.actor->stats().dexterity + swing(rng), action});
    }
    std::sort(turns.begin(), turns.end(),
              [](const Turn& a, const Turn& b) { return a.speed > b.speed; });

    std::queue<Action> queue;
    for (const Turn& turn : turns) queue.push(turn.action);
    return queue;
}

// Carries out one action, and returns a line describing it.
std::string resolve(const Action& action, Player& player) {
    switch (action.type) {
        case ActionType::Attack: {
            const int damage = action.actor->attack(action.target);
            return action.actor->name() + " hits " + action.target->name() + " for " +
                   std::to_string(damage) + ".";
        }
        case ActionType::Drink: {  // only the player carries items
            const int healed = player.drink(action.item);
            return player.name() + " drinks: " + itemName(action.item) + ". Recovers " +
                   std::to_string(healed) + " HP.";
        }
    }
    return "";
}

}  // namespace

void runBattle(Player& player, Fighter& enemy, std::mt19937& rng) {
    std::vector<std::string> log;
    int selected = kAttack;

    while (player.isAlive() && enemy.isAlive()) {
        // Decision stage: everyone chooses an action, the enemy before the player.
        std::vector<Action> actions;
        actions.push_back({ActionType::Attack, &enemy, &player});

        const std::optional<Action> choice = choosePlayerAction(player, enemy, log, selected);
        if (!choice) return;
        actions.push_back(*choice);

        std::queue<Action> queue = makeQueue(actions, rng);

        // Resolution stage: play the actions one by one until none are left.
        log.clear();
        while (!queue.empty()) {
            const Action action = queue.front();
            queue.pop();
            if (!action.actor->isAlive()) continue;  // died before their turn came
            log.push_back(resolve(action, player));
        }
    }

    const Fighter& loser = player.isAlive() ? enemy : player;
    do {
        drawBattle(player, {&enemy}, log, loser.name() + " is defeated. Press Enter.");
        refresh();
    } while (!isEnter(readKey()));
}
