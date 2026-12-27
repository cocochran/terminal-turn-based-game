#include "player.hpp"

#include "map.hpp"

bool Player::move(Map& map, Direction direction) {
    return map.moveObject(*this, neighbour(position(), direction));
}

void Player::add_to_inventory(const Item& item) {
    ++inventory_[item.type()];  // a type we don't have yet starts at 0
}
