#pragma once

#include "fighter.hpp"
#include "player.hpp"

// Runs a battle until one side is out of health. For debugging, Enter leaves early.
void runBattle(Player& player, Fighter& enemy);
