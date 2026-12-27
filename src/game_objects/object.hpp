#pragma once

#include <string>
#include <utility>

struct Stats {
    int strength = 0;
    int dexterity = 0;
    int lifeforce = 0;
    int mental = 0;
    int cunning = 0;
};

// What everything in the game has, whether it's on the map or in a battle.
class Object {
public:
    explicit Object(std::string name, Stats stats = {})
        : name_(std::move(name)), stats_(stats) {}
    virtual ~Object() = default;

    const std::string& name() const { return name_; }
    const Stats& stats() const { return stats_; }

private:
    std::string name_;
    Stats stats_;
};
