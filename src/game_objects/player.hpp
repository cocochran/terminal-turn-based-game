#pragma once

#include <map>
#include <string>
#include <utility>

#include "game_objects/fighter.hpp"
#include "game_objects/item.hpp"
#include "game_objects/map_object.hpp"

// How many tiles ahead the player can see.
constexpr int kSightDistance = 4;

class Player : public Fighter, public MapObject {
public:
    Player(Position position, std::string name, Stats stats)
        : Fighter(std::move(name), stats), MapObject(position) {}
    char symbol() const override { return '@'; }
    Priority priority() const override { return Priority::Player; }

    Direction facing() const { return facing_; }
    Direction away() const;
    void turnLeft() { facing_ = counterclockwise(facing_); }
    void turnRight() { facing_ = clockwise(facing_); }

    // Takes one step in the direction the player is facing. Returns false if
    // something blocks the way.
    bool moveForward(Map& map);
    bool moveBackward(Map& map);

    // Marks everything the player can see from here as explored.
    void look(Map& map) const;

    void add_to_inventory(const Item& item);
    const std::map<ItemType, int>& inventory() const { return inventory_; }

    // Puts on an item from the inventory. Anything already in that slot goes back
    // into the inventory. Returns false if the item can't be worn or isn't carried.
    bool equip(ItemType type);

    // Drinks a health potion from the inventory. Returns the health gained, or 0 if
    // nothing was drunk: at full health the potion is kept.
    int drink(ItemType type);

    // What is being worn. Empty slots aren't in the map.
    const std::map<Slot, ItemType>& equipment() const { return equipment_; }

    // Everything being worn, added together.
    int armor() const override;

private:
    // Removes one of these from the inventory. Returns false if there are none.
    bool takeFromInventory(ItemType type);

    Direction facing_ = Direction::East;
    std::map<ItemType, int> inventory_;  // how many of each item are being carried
    std::map<Slot, ItemType> equipment_;
};
