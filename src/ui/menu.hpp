#pragma once

#include <optional>

#include "game_objects/player.hpp"

// Opens the menu: first what the player is wearing, then their items. The left and
// right arrow keys switch between the two, and i closes it.
void showMenu(Player& player);

// The same menu during a battle, opening on the items. Choosing a potion closes it and returns the potion
// without drinking it, because that has to wait for the player's turn.
std::optional<ItemType> showBattleMenu(Player& player);
