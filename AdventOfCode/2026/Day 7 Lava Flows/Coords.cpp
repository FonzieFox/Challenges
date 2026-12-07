#include "Coords.h"

#include <ranges>

void Coords::addMiddle(const string& id, const string &relativeId1, const string &relativeId2) {
        items[id] = MiddleCoord{relativeId1, relativeId2};
}

void Coords::addRelative(const string& id, const int x, const int y, const string &relativeId) {
        items[id] = RelativeCoord{x, y, relativeId};
}

void Coords::addKnown(const string& id, const int x, const int y) {
        items[id] = Position{x, y};
}

Position Coords::getCoords(const string& id) {
        const auto& coord = items[id];
        if (const auto* middle = std::get_if<MiddleCoord>(&coord)) {
                auto [x1, y1] = getCoords(middle->relativeId1);
                auto [x2, y2] = getCoords(middle->relativeId2);
                return {(x1+x2)/2, (y1+y2)/2};
        } if (const auto* relative = std::get_if<RelativeCoord>(&coord)) {
                auto [x1, y1] = getCoords(relative->relativeId1);
                return {x1 + relative->x, y1 + relative->y};
        } if (const auto* position = std::get_if<Position>(&coord)) {
                return {position->x, position->y};
        }
        return {-1, -1};
}