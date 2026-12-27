#pragma once

#include <algorithm>
#include <string>
#include <utility>

#include "game_objects/object.hpp"

// Anything that can take part in a battle. It adds health to what every object has.
class Fighter : public Object {
public:
    // Starts at full health.
    Fighter(std::string name, Stats stats)
        : Object(std::move(name), stats), health_(maxHealth()) {}

    int health() const { return health_; }
    int maxHealth() const { return stats().lifeforce * kHealthPerLifeforce; }
    bool isAlive() const { return health_ > 0; }

    // Gives health back, up to the maximum. Returns how much was really gained.
    int heal(int amount) {
        const int before = health_;
        health_ = std::min(maxHealth(), health_ + amount);
        return health_ - before;
    }

    // The percentage of damage this fighter blocks.
    virtual int armor() const { return 0; }

    // Hits the target for one damage per point of strength, less what its armor
    // blocks, and returns the damage. Fractions are dropped, but a hit always does
    // at least 1. The target must not be nullptr.
    int attack(Fighter* target) const {
        const int damage = std::max(1, stats().strength * (100 - target->armor()) / 100);
        target->health_ = std::max(0, target->health_ - damage);
        return damage;
    }

private:
    static constexpr int kHealthPerLifeforce = 5;

    int health_;
};
