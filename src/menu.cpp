#include "menu.hpp"

#include "equipment_screen.hpp"
#include "inventory_screen.hpp"

void showMenu(Player& player) {
    // Each screen returns true to switch to the other one, or false to close.
    while (showEquipment(player) && showInventory(player)) {
    }
}
