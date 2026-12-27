#pragma once

#include <optional>

#include "game_objects/map_object.hpp"
#include "game_objects/object.hpp"

enum class ItemType {
    Mead,
    Tobacco,
    Helmet,
    Breastplate,
    Greaves,
    Boots,
    MinorHealthPotion,
    MajorHealthPotion,
};

// The places on the body where something can be worn.
enum class Slot { Head, Torso, Legs, Feet };

// The name to show the player.
const char* itemName(ItemType type);
const char* slotName(Slot slot);

// Where this item is worn, or nothing if it can't be.
std::optional<Slot> slotFor(ItemType type);

// The percentage of damage this item blocks while it is worn.
int armorOf(ItemType type);

// How much health drinking this item gives back. 0 if it isn't a health potion.
int healingOf(ItemType type);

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
