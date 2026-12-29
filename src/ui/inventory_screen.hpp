#pragma once

#include <optional>

#include "game_objects/player.hpp"

// Lists what the player carries, nine items at a time. The up and down arrow keys
// scroll to the rest, and the number keys use an item or put it on. Returns true
// if the player wants to see what they are wearing next, or false to close the menu.
//
// In a battle, pass somewhere to store a potion. Choosing one then stores it there
// and closes the menu, instead of drinking it right away.
bool showInventory(Player& player, std::optional<ItemType>* battlePotion = nullptr);
