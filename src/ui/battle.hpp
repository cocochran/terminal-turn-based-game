#pragma once

#include "game_objects/fighter.hpp"
#include "game_objects/player.hpp"

// Runs a battle until one side is out of health. For debugging, Enter leaves early.
void runBattle(Player& player, Fighter& enemy);
