#pragma once

#include "map_object.hpp"
#include "object.hpp"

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
