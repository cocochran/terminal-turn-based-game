#pragma once

#include "game_objects/player.hpp"

// Shows what the player is wearing, around a drawing of a body. Returns true if
// the player wants to see their items next, or false to close the menu.
bool showEquipment(const Player& player);
