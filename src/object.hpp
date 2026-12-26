#pragma once

#include <map>
#include <string>
#include <utility>

#include "map_object.hpp"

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

enum class ItemType { Mead, Tobacco };

// The name to show the player.
const char* itemName(ItemType type);

class Item : public Object, public MapObject {
public:
    Item(Position position, ItemType type)
        : Object(itemName(type)), MapObject(position), type_(type) {}
    char symbol() const override { return '!'; }
    Priority priority() const override { return Priority::Item; }
    ItemType type() const { return type_; }

private:
    ItemType type_;
};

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

class Enemy : public Object, public MapObject {
public:
    Enemy(Position position, std::string name, Stats stats = {})
        : Object(std::move(name), stats), MapObject(position) {}
    char symbol() const override { return 'E'; }
    Priority priority() const override { return Priority::Enemy; }
};
