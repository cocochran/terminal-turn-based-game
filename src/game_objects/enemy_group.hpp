#pragma once

#include <memory>
#include <utility>
#include <vector>

#include "game_objects/enemy.hpp"
#include "game_objects/group.hpp"
#include "game_objects/map_object.hpp"

// A group of enemies standing on one tile of the map. Unlike a plain group, it owns
// its members.
class EnemyGroup : public Group, public MapObject {
public:
    // Every group has at least one enemy, whose symbol stands for all of them.
    EnemyGroup(Position position, std::unique_ptr<Enemy> leader)
        : MapObject(position) {
        addEnemy(std::move(leader));
    }

    void addEnemy(std::unique_ptr<Enemy> enemy) {
        add(enemy.get());
        enemies_.push_back(std::move(enemy));
    }

    char symbol() const override { return enemies_.front()->symbol(); }
    Priority priority() const override { return Priority::Enemy; }

private:
    std::vector<std::unique_ptr<Enemy>> enemies_;
};
