#pragma once

#include <string>
#include <vector>

#include "game_objects/fighter.hpp"

// The fighters on one side of a battle: the player's party, or a group of enemies.
// A lone enemy is a group of one.
//
// A group only points to its members. Something else owns them, and has to keep them
// around for as long as the group.
class Group {
public:
    void add(Fighter* member) { members_.push_back(member); }

    // Everyone in the group, in the order they joined, including the dead.
    const std::vector<Fighter*>& members() const { return members_; }

    // Only those who can still fight.
    std::vector<Fighter*> living() const;

    // Whether anyone can still fight.
    bool isAlive() const { return !living().empty(); }

    bool contains(const Fighter& fighter) const;

    // The fighter's name, with a letter added if others here share it: "Wolf B".
    std::string nameOf(const Fighter& fighter) const;

private:
    std::vector<Fighter*> members_;
};
