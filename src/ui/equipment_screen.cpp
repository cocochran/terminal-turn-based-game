#include "ui/equipment_screen.hpp"

#include <curses.h>

#include <algorithm>
#include <string>

#include "ui/body_art.hpp"
#include "ui/keyboard.hpp"

namespace {

// Draws the body in the middle of the window, with the name of what is worn next
// to each part of it.
void drawBody(const Player& player) {
    const BodyArt& art = LINES >= static_cast<int>(kLargeBody.lines.size()) ? kLargeBody
                                                                            : kSmallBody;
    const int height = static_cast<int>(art.lines.size());
    const int top = std::max(0, (LINES - height) / 2);
    const int left = std::max(0, (COLS - art.width) / 2);

    for (int i = 0; i < height; ++i) {
        mvaddstr(top + i, left, art.lines[i].c_str());
    }

    const auto wornOn = [&player](Slot slot) -> std::string {
        const auto worn = player.equipment().find(slot);
        return worn == player.equipment().end() ? "(empty)" : itemName(worn->second);
    };
    // The names go in the blank edges of the drawing.
    const auto drawLeft = [&](int row, const std::string& name) {
        const int end = left + art.margin;
        mvaddstr(top + row, std::max(0, end - static_cast<int>(name.size())), name.c_str());
    };
    const auto drawRight = [&](int row, const std::string& name) {
        mvaddstr(top + row, left + art.width - art.margin, name.c_str());
    };

    drawLeft(art.headRow, wornOn(Slot::Head));
    drawRight(art.torsoRow, wornOn(Slot::Torso));
    drawLeft(art.legsRow, wornOn(Slot::Legs));
    drawRight(art.feetRow, wornOn(Slot::Feet));
}

}  // namespace

bool showEquipment(const Player& player) {
    while (true) {
        erase();
        drawBody(player);
        mvaddstr(0, 2, "WEARING");
        mvprintw(1, 2, "Armor: %d%%", player.armor());
        mvaddstr(LINES - 2, 2, "Right arrow: items");
        mvaddstr(LINES - 1, 2, "i: close");
        refresh();

        switch (readKey()) {
            case KEY_RIGHT: return true;
            case 'i': return false;
        }
    }
}
