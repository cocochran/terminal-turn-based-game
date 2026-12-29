#pragma once

#include "game_objects/fighter.hpp"
#include "game_objects/item.hpp"

enum class ActionType { Attack, Drink };

// What one fighter has decided to do in a round of battle.
struct Action {
    ActionType type;
    Fighter* actor;
    Fighter* target;
    ItemType item = {};  // only used by Drink
};
