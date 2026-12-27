#pragma once

#include "map_object.hpp"
#include "object.hpp"

// The way to the next floor. It only marks the spot: main builds the new floor
// when the player steps here.
class Exit : public Object, public MapObject {
public:
    explicit Exit(Position position) : Object("Exit"), MapObject(position) {}
    char symbol() const override { return '>'; }
    Priority priority() const override { return Priority::Exit; }
};
