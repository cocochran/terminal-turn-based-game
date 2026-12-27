#include "item.hpp"

const char* itemName(ItemType type) {
    switch (type) {
        case ItemType::Mead: return "Mead";
        case ItemType::Tobacco: return "Tobacco";
    }
    return "?";
}
