#pragma once

#include <random>

#include "game_objects/fighter.hpp"
#include "game_objects/player.hpp"

// Runs a battle until one side is out of health. For debugging, x leaves early.
void runBattle(Player& player, Fighter& enemy, std::mt19937& rng);
