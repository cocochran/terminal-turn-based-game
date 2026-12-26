#pragma once

#include <random>

#include "map.hpp"

// Creates a floor of winding corridors where every open tile can be reached.
// Width and height must be odd numbers, so that walls fit between corridors.
Map generateMap(int width, int height, std::mt19937& rng, double kLoopChance);
