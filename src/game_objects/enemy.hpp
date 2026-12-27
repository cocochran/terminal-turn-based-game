#pragma once

#include <string>
#include <utility>

#include "game_objects/fighter.hpp"
#include "game_objects/map_object.hpp"

// What all enemies share. Each kind of enemy below adds its own symbol and stats.
class Enemy : public Fighter, public MapObject {
public:
    Enemy(Position position, std::string name, Stats stats)
        : Fighter(std::move(name), stats), MapObject(position) {}
    Priority priority() const override { return Priority::Enemy; }
};

// Strong and fast, but simple-minded.
class Wolf : public Enemy {
public:
    explicit Wolf(Position position)
        : Enemy(position, "Wolf",
                {.strength = 4, .dexterity = 6, .lifeforce = 4, .mental = 1, .cunning = 2}) {}
    char symbol() const override { return 'w'; }
};

// Weak, but cunning.
class Goblin : public Enemy {
public:
    explicit Goblin(Position position)
        : Enemy(position, "Goblin",
                {.strength = 2, .dexterity = 4, .lifeforce = 3, .mental = 3, .cunning = 6}) {}
    char symbol() const override { return 'g'; }
};
