#pragma once

#include "game_objects/player.hpp"
#include "map_generation/map.hpp"

// The size of the view on the screen, in characters.
constexpr int kViewWidth = 35;
constexpr int kViewHeight = 17;

// Draws what the player sees, with its top left corner at the given place on the
// screen.
void drawFirstPersonView(const Map& map, const Player& player, int top, int left);

// Draws one line, as wide as the view: the way the player is facing in the middle,
// and what is to their left and right on either side.
void drawCompass(Direction facing, int top, int left);
