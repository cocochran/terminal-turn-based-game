#include "game_objects/player.hpp"

#include "map_generation/map.hpp"

bool Player::moveForward(Map& map) {
    return map.moveObject(*this, neighbour(position(), facing_));
}

void Player::add_to_inventory(const Item& item) {
    ++inventory_[item.type()];  // a type we don't have yet starts at 0
}

bool Player::equip(ItemType type) {
    const std::optional<Slot> slot = slotFor(type);
    const auto carried = inventory_.find(type);
    if (!slot || carried == inventory_.end()) return false;

    // Take one out of the inventory, and drop the entry when none are left.
    --carried->second;
    if (carried->second == 0) inventory_.erase(carried);

    const auto worn = equipment_.find(*slot);
    if (worn != equipment_.end()) ++inventory_[worn->second];

    equipment_[*slot] = type;
    return true;
}

int Player::armor() const {
    int total = 0;
    for (const auto& [slot, type] : equipment_) total += armorOf(type);
    return total;
}
