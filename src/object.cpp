#include "object.hpp"

#include "map.hpp"

bool Player::move(Map& map, Direction direction) {
    return map.moveObject(*this, neighbour(position(), direction));
}
