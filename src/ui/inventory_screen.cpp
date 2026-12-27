#include "ui/inventory_screen.hpp"

#include <curses.h>

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "ui/keyboard.hpp"

bool showInventory(Player& player) {
    constexpr int kRows = 3;
    constexpr int kColumns = 3;
    constexpr int kPerPage = kRows * kColumns;
    constexpr int kColumnWidth = 20;

    int page = 0;
    std::string message;

    while (true) {
        // A map can't be indexed by number, so copy it into a vector. This happens
        // every time around, because putting something on changes the inventory.
        const std::vector<std::pair<ItemType, int>> items(player.inventory().begin(),
                                                          player.inventory().end());
        const int count = static_cast<int>(items.size());
        const int pages = std::max(1, (count + kPerPage - 1) / kPerPage);  // rounds up
        page = std::min(page, pages - 1);

        erase();
        mvaddstr(1, 2, "INVENTORY");
        if (count == 0) mvaddstr(3, 2, "You aren't carrying anything.");

        // Fill each column from top to bottom before starting the next one.
        const int first = page * kPerPage;
        const int last = std::min(first + kPerPage, count);
        for (int i = first; i < last; ++i) {
            const int row = (i - first) % kRows;
            const int column = (i - first) / kRows;
            const auto& [type, amount] = items[i];
            mvprintw(3 + row, 2 + column * kColumnWidth, "%d. %s x%d", i - first + 1,
                     itemName(type), amount);
        }

        if (pages > 1) {
            mvprintw(7, 2, "Page %d of %d. Scroll with the up and down arrow keys.",
                     page + 1, pages);
        }
        mvaddstr(9, 2, message.c_str());
        mvaddstr(11, 2, "Press a number to wear that item.");
        mvaddstr(LINES - 2, 2, "Left arrow: worn");
        mvaddstr(LINES - 1, 2, "i: close");
        refresh();

        const int key = readKey();
        message.clear();
        if (key >= '1' && key <= '9') {
            const int chosen = first + (key - '1');
            if (chosen < last) {
                const std::string name = itemName(items[chosen].first);
                message = player.equip(items[chosen].first) ? "You put on: " + name + "."
                                                            : name + " can't be worn.";
            }
        }
        switch (key) {
            case KEY_UP: page = std::max(page - 1, 0); break;
            case KEY_DOWN: page = std::min(page + 1, pages - 1); break;
            case KEY_LEFT: return true;
            case 'i': return false;
        }
    }
}
