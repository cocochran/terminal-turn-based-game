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

// Slow and harmless-looking, but takes a long time to kill.
class Sludge : public Enemy {
public:
    explicit Sludge(Position position)
        : Enemy(position, "Sludge",
                {.strength = 2, .dexterity = 1, .lifeforce = 9, .mental = 1, .cunning = 1}) {}
    char symbol() const override { return 's'; }
};

// Slow, but tough and strong.
class Rootman : public Enemy {
public:
    explicit Rootman(Position position)
        : Enemy(position, "Rootman",
                {.strength = 4, .dexterity = 1, .lifeforce = 7, .mental = 3, .cunning = 2}) {}
    char symbol() const override { return 'r'; }
};

// Fragile and barely able to hurt anyone, but with a powerful mind.
class Flower : public Enemy {
public:
    explicit Flower(Position position)
        : Enemy(position, "Flower",
                {.strength = 1, .dexterity = 1, .lifeforce = 2, .mental = 8, .cunning = 7}) {}
    char symbol() const override { return 'f'; }
};

// Hits harder than anything else, but has little else going for it.
class Reanimite : public Enemy {
public:
    explicit Reanimite(Position position)
        : Enemy(position, "Reanimite",
                {.strength = 6, .dexterity = 3, .lifeforce = 4, .mental = 1, .cunning = 1}) {}
    char symbol() const override { return 'R'; }
};
