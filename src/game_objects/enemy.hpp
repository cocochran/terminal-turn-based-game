#pragma once

#include <string>
#include <utility>

#include "game_objects/fighter.hpp"

// What all enemies share. Each kind of enemy below adds its own symbol and stats.
// Enemies don't stand on the map themselves: the EnemyGroup they belong to does.
class Enemy : public Fighter {
public:
    Enemy(std::string name, Stats stats) : Fighter(std::move(name), stats) {}

    // The character that stands for this kind of enemy on the map.
    virtual char symbol() const = 0;
};

// Strong and fast, but simple-minded.
class Wolf : public Enemy {
public:
    Wolf()
        : Enemy("Wolf",
                {.strength = 4, .dexterity = 6, .lifeforce = 4, .mental = 1, .cunning = 2}) {}
    char symbol() const override { return 'w'; }
};

// Weak, but cunning.
class Goblin : public Enemy {
public:
    Goblin()
        : Enemy("Goblin",
                {.strength = 2, .dexterity = 4, .lifeforce = 3, .mental = 3, .cunning = 6}) {}
    char symbol() const override { return 'g'; }
};

// Slow and harmless-looking, but takes a long time to kill.
class Sludge : public Enemy {
public:
    Sludge()
        : Enemy("Sludge",
                {.strength = 2, .dexterity = 1, .lifeforce = 9, .mental = 1, .cunning = 1}) {}
    char symbol() const override { return 's'; }
};

// Slow, but tough and strong.
class Rootman : public Enemy {
public:
    Rootman()
        : Enemy("Rootman",
                {.strength = 4, .dexterity = 1, .lifeforce = 7, .mental = 3, .cunning = 2}) {}
    char symbol() const override { return 'r'; }
};

// Fragile and barely able to hurt anyone, but with a powerful mind.
class Flower : public Enemy {
public:
    Flower()
        : Enemy("Flower",
                {.strength = 1, .dexterity = 1, .lifeforce = 2, .mental = 8, .cunning = 7}) {}
    char symbol() const override { return 'f'; }
};

// Hits harder than anything else, but has little else going for it.
class Reanimite : public Enemy {
public:
    Reanimite()
        : Enemy("Reanimite",
                {.strength = 6, .dexterity = 3, .lifeforce = 4, .mental = 1, .cunning = 1}) {}
    char symbol() const override { return 'R'; }
};
