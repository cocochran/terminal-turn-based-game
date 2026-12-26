#include "object.hpp"

#include "map.hpp"

const char* itemName(ItemType type) {
    switch (type) {
        case ItemType::Mead: return "Mead";
        case ItemType::Tobacco: return "Tobacco";
    }
    return "?";
}

bool Player::move(Map& map, Direction direction) {
    return map.moveObject(*this, neighbour(position(), direction));
}

void Player::add_to_inventory(const Item& item) {
    ++inventory_[item.type()];  // a type we don't have yet starts at 0
}
