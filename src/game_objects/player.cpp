#include "game_objects/player.hpp"

#include "map_generation/map.hpp"


Direction Player::away() const { return clockwise(clockwise(facing_)); }

bool Player::moveForward(Map& map) {
    return map.moveObject(*this, neighbour(position(), facing_));
}

bool Player::moveBackward(Map& map) {
    return map.moveObject(*this, neighbour(position(), away()));
}

void Player::look(Map& map) const {
    Position tile = position();
    map.explore(tile);

    for (int distance = 0; distance < kSightDistance; ++distance) {
        const Position next = neighbour(tile, facing_);
        const bool wallAhead = map.at(next) == Tile::Wall;

        for (const Direction side : {counterclockwise(facing_), clockwise(facing_)}) {
            const Position beside = neighbour(tile, side);
            map.explore(beside);

            // The wall at the far side of a passage, or the corner of a dead end.
            if (wallAhead || map.at(beside) == Tile::Floor) {
                map.explore(neighbour(beside, facing_));
            }
        }

        map.explore(next);
        if (wallAhead) return;  // nothing can be seen behind it
        tile = next;
    }
}

void Player::add_to_inventory(const Item& item) {
    ++inventory_[item.type()];  // a type we don't have yet starts at 0
}

bool Player::takeFromInventory(ItemType type) {
    const auto carried = inventory_.find(type);
    if (carried == inventory_.end()) return false;

    --carried->second;
    if (carried->second == 0) inventory_.erase(carried);  // that was the last one
    return true;
}

int Player::drink(ItemType type) {
    if (healingOf(type) == 0 || health() == maxHealth()) return 0;
    if (!takeFromInventory(type)) return 0;
    return heal(healingOf(type));
}

bool Player::equip(ItemType type) {
    const std::optional<Slot> slot = slotFor(type);
    if (!slot || !takeFromInventory(type)) return false;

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
