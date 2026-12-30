#pragma once

#include <random>

#include "game_objects/group.hpp"
#include "game_objects/player.hpp"

// Runs a battle until the player or all of the enemies are out of health. The party
// includes the player. For debugging, x leaves early.
void runBattle(Player& player, const Group& party, const Group& enemies,
               std::mt19937& rng);
