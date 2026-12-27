#pragma once

#include <map>
#include <string>
#include <utility>

#include "item.hpp"
#include "map_object.hpp"
#include "object.hpp"

class Player : public Object, public MapObject {
public:
    Player(Position position, std::string name, Stats stats = {})
        : Object(std::move(name), stats), MapObject(position) {}
    char symbol() const override { return '@'; }
    Priority priority() const override { return Priority::Player; }

    // Takes one step. Returns false if something blocks the way.
    bool move(Map& map, Direction direction);
    void add_to_inventory(const Item& item);
    const std::map<ItemType, int>& inventory() const { return inventory_; }

private:
    std::map<ItemType, int> inventory_;  // how many of each item are being carried
};
