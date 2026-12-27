#include "ui/menu.hpp"

#include "ui/equipment_screen.hpp"
#include "ui/inventory_screen.hpp"

void showMenu(Player& player) {
    // Each screen returns true to switch to the other one, or false to close.
    while (showEquipment(player) && showInventory(player)) {
    }
}
