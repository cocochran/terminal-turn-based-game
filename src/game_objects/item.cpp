#include "game_objects/item.hpp"

const char* itemName(ItemType type) {
    switch (type) {
        case ItemType::Mead: return "Mead";
        case ItemType::Tobacco: return "Tobacco";
        case ItemType::Helmet: return "Helmet";
        case ItemType::Breastplate: return "Breastplate";
        case ItemType::Greaves: return "Greaves";
        case ItemType::Boots: return "Boots";
        case ItemType::MinorHealthPotion: return "Minor Health Potion";
        case ItemType::MajorHealthPotion: return "Major Health Potion";
    }
    return "?";
}

const char* slotName(Slot slot) {
    switch (slot) {
        case Slot::Head: return "Head";
        case Slot::Torso: return "Torso";
        case Slot::Legs: return "Legs";
        case Slot::Feet: return "Feet";
    }
    return "?";
}

std::optional<Slot> slotFor(ItemType type) {
    switch (type) {
        case ItemType::Helmet: return Slot::Head;
        case ItemType::Breastplate: return Slot::Torso;
        case ItemType::Greaves: return Slot::Legs;
        case ItemType::Boots: return Slot::Feet;
        default: return std::nullopt;
    }
}

int healingOf(ItemType type) {
    switch (type) {
        case ItemType::MinorHealthPotion: return 8;
        case ItemType::MajorHealthPotion: return 20;
        default: return 0;
    }
}

int armorOf(ItemType type) {
    switch (type) {
        case ItemType::Helmet: return 10;
        case ItemType::Breastplate: return 20;
        case ItemType::Greaves: return 15;
        case ItemType::Boots: return 5;
        default: return 0;
    }
}
