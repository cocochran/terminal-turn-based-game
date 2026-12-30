#pragma once

#include "game_objects/player.hpp"
#include "map_generation/map.hpp"

// How many tiles the mini map shows on each side of the player.
constexpr int kMiniMapReach = 3;
constexpr int kMiniMapTiles = kMiniMapReach * 2 + 1;  // the player's own tile too

// The width of the mini map on the screen, in characters, with the frame around it.
constexpr int kMiniMapWidth = kMiniMapTiles * 2 + 2;

// Draws the explored tiles around the player. It turns with them, so up is always
// straight ahead. The top left corner of the frame goes at the given place on the
// screen.
void drawMiniMap(const Map& map, const Player& player, int top, int left);

// Shows the explored part of the floor from above until the player presses m. They
// can't move while looking at it.
void showMap(const Map& map, const Player& player);
