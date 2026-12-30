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
// middle of its own. That keeps them symmetrical however many there are. The dead
// keep their place, so nobody jumps around. A target, if there is one, is marked.
void drawEnemies(const Group& enemies, const Fighter* target) {
    const int count = static_cast<int>(enemies.members().size());
    const int row = (LINES - 13) / 2;  // halfway down the space above the log

    for (int i = 0; i < count; ++i) {
        const int middle = COLS * (2 * i + 1) / (2 * count);
        const Fighter* enemy = enemies.members()[i];

        if (enemy == target) {
            attron(A_REVERSE);
            drawCentred(row - 1, middle, "> " + enemies.nameOf(*enemy) + " <");
            attroff(A_REVERSE);
        } else {
            drawCentred(row - 1, middle, enemies.nameOf(*enemy));
        }
        move(row, std::max(0, middle - (kBarWidth + 2) / 2));  // + 2 for the brackets
        drawHealthBar(*enemy);
    }
}

// The log holds what happened in the last round, one line per action.
void drawBattle(const Player& player, const Group& enemies,
                const std::vector<std::string>& log, const std::string& message,
                const Fighter* target = nullptr) {
    erase();
    mvaddstr(1, 2, "BATTLE");
    drawEnemies(enemies, target);

    // The last line always lands in the same place, just above the message.
    int row = LINES - 8 - static_cast<int>(log.size());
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
}

// Goes on the right, because the player's health is in the left corner.
void drawHelp(const std::string& help) {
    mvaddstr(LINES - 1, std::max(0, COLS - static_cast<int>(help.size()) - 2), help.c_str());
}

// Lets the player pick a living enemy, starting from the one they picked last time.
// Returns nullptr if they go back instead.
Fighter* chooseTarget(const Player& player, const Group& enemies,
                      const std::vector<std::string>& log, const Fighter* lastTarget) {
    const std::vector<Fighter*> choices = enemies.living();
    if (choices.size() == 1) return choices.front();  // nothing to choose

    const auto last = std::find(choices.begin(), choices.end(), lastTarget);
    int chosen = last == choices.end() ? 0 : static_cast<int>(last - choices.begin());

    while (true) {
        drawBattle(player, enemies, log, "Attack which enemy?", choices[chosen]);
        drawButtons(kAttack);
        drawHelp("Left/right: choose   Enter: confirm   x: go back");
        refresh();

        const int key = readKey();
        if (key == 'x') return nullptr;
        if (isEnter(key)) return choices[chosen];
        if (key == KEY_LEFT || key == 'a') chosen = std::max(chosen - 1, 0);
        if (key == KEY_RIGHT || key == 'd') {
            chosen = std::min(chosen + 1, static_cast<int>(choices.size()) - 1);
        }
    }
}

// Waits for the player to choose an action. Returns nothing if they leave instead.
// The selected button and the target are remembered from one round to the next.
std::optional<Action> choosePlayerAction(Player& player, const Group& enemies,
                                         const std::vector<std::string>& log,
                                         int& selected, Fighter*& lastTarget) {
    std::string message;
    while (true) {
        drawBattle(player, enemies, log, message);
        drawButtons(selected);
        drawHelp("Left/right: choose   Enter: confirm   x: leave (debug)");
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
            case kAttack:
                if (Fighter* target = chooseTarget(player, enemies, log, lastTarget)) {
                    lastTarget = target;
                    return Action{ActionType::Attack, &player, target};
                }
                break;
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

// Decides what an enemy does this round. For now, all of them attack someone at random.
Action chooseEnemyAction(Fighter* enemy, const Group& party, std::mt19937& rng) {
    const std::vector<Fighter*> targets = party.living();
    std::uniform_int_distribution<std::size_t> pick(0, targets.size() - 1);
    return {ActionType::Attack, enemy, targets[pick(rng)]};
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
std::string resolve(const Action& action, Player& player, const Group& party,
                    const Group& enemies) {
    switch (action.type) {
        case ActionType::Attack: {
            // Each attack crosses from one side to the other.
            const bool byEnemy = enemies.contains(*action.actor);
            const std::string actor = (byEnemy ? enemies : party).nameOf(*action.actor);
            const std::string target = (byEnemy ? party : enemies).nameOf(*action.target);

            // Whoever they were aiming at died earlier this round.
            if (!action.target->isAlive()) {
                return actor + " attacks " + target + ", who is already dead.";
            }
            const int damage = action.actor->attack(action.target);
            return actor + " hits " + target + " for " + std::to_string(damage) + ".";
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

void runBattle(Player& player, const Group& party, const Group& enemies,
               std::mt19937& rng) {
    std::vector<std::string> log;
    int selected = kAttack;
    Fighter* lastTarget = nullptr;

    while (player.isAlive() && enemies.isAlive()) {
        // Decision stage: everyone chooses an action, the enemies before the player.
        std::vector<Action> actions;
        for (Fighter* enemy : enemies.living()) {
            actions.push_back(chooseEnemyAction(enemy, party, rng));
        }

        const std::optional<Action> choice =
            choosePlayerAction(player, enemies, log, selected, lastTarget);
        if (!choice) return;
        actions.push_back(*choice);

        std::queue<Action> queue = makeQueue(actions, rng);

        // Resolution stage: play the actions one by one until none are left, or until
        // the player dies.
        log.clear();
        while (!queue.empty() && player.isAlive()) {
            const Action action = queue.front();
            queue.pop();
            if (!action.actor->isAlive()) continue;  // died before their turn came
            log.push_back(resolve(action, player, party, enemies));
        }
    }

    const std::string result =
        player.isAlive() ? "You win!" : player.name() + " is defeated.";
    do {
        drawBattle(player, enemies, log, result + " Press Enter.");
        refresh();
    } while (!isEnter(readKey()));
}
