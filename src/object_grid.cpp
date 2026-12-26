#include "object_grid.hpp"

#include <utility>

#include "map.hpp"

ObjectGrid::ObjectGrid(int width, int height)
    : width_(width), tiles_(width * height) {}

void ObjectGrid::add(std::unique_ptr<MapObject> object) {
    TileObjects& tile = tiles_.at(index(object->position()));
    tile.push_back(std::move(object));
}

std::unique_ptr<MapObject> ObjectGrid::remove(const MapObject& object) {
    TileObjects& tile = tiles_.at(index(object.position()));
    for (auto it = tile.begin(); it != tile.end(); ++it) {
        if (it->get() == &object) {
            std::unique_ptr<MapObject> removed = std::move(*it);
            tile.erase(it);
            return removed;
        }
    }
    return nullptr;
}

const TileObjects& ObjectGrid::at(Position p) const {
    return tiles_.at(index(p));
}

const MapObject* ObjectGrid::topAt(Position p) const {
    const MapObject* top = nullptr;
    for (const auto& object : at(p)) {
        if (!top || object->priority() > top->priority()) top = object.get();
    }
    return top;
}

int ObjectGrid::index(Position p) const {
    return p.y * width_ + p.x;
}
