#pragma once

#include "game_objects/player.hpp"

// Lists what the player carries, nine items at a time. The up and down arrow keys
// scroll to the rest, and the number keys use an item or put it on. Returns true
// if the player wants to see what they are wearing next, or false to close the menu.
bool showInventory(Player& player);
