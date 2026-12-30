#include "game_objects/group.hpp"

#include <algorithm>

std::vector<Fighter*> Group::living() const {
    std::vector<Fighter*> result;
    for (Fighter* member : members_) {
        if (member->isAlive()) result.push_back(member);
    }
    return result;
}

bool Group::contains(const Fighter& fighter) const {
    return std::find(members_.begin(), members_.end(), &fighter) != members_.end();
}

std::string Group::nameOf(const Fighter& fighter) const {
    int sameName = 0;
    char letter = 'A';
    for (const Fighter* member : members_) {
        if (member == &fighter) letter = static_cast<char>('A' + sameName);
        if (member->name() == fighter.name()) ++sameName;
    }
    return sameName > 1 ? fighter.name() + " " + letter : fighter.name();
}
