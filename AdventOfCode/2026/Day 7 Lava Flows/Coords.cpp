#include "Coords.h"

#include <ranges>

void Coords::addUnknownMiddle(const string& id, const string &relativeId1, const string &relativeId2) {
        unknownCoords[id] = MiddleCoord{relativeId1, relativeId2};
}

void Coords::addUnknownRelative(const string& id, const int x, const int y, const string &relativeId) {
        unknownCoords[id] = RelativeCoord{x, y, relativeId};
}

void Coords::addKnown(const string& id, const int x, const int y) {
        knownCoords[id] = Position{x, y};
}

void Coords::moveToKnown(const string& id, const int x, const int y) {
        unknownCoords.erase(id);
        knownCoords[id] = Position{x, y};
}

bool Coords::isCoordKnown(const string& id) const {
        return knownCoords.contains(id);
}


void Coords::process() {
        while (!unknownCoords.empty()) {
                vector<string> toDelete;
                for (const string& key: unknownCoords | views::keys) {
                        auto& coord = unknownCoords[key];

                        if (const auto* middle = std::get_if<MiddleCoord>(&coord)) {
                                if (isCoordKnown(middle->relativeId2) &&
                                        middle->relativeId1 != middle->relativeId2) {
                                        addKnown(key,
                                                (knownCoords[middle->relativeId1].x + knownCoords[middle->relativeId2].x) /2,
                                                (knownCoords[middle->relativeId1].y + knownCoords[middle->relativeId2].y) /2);
                                        toDelete.push_back(key);
                                }
                        } else if (const auto* relative = std::get_if<RelativeCoord>(&coord))
                                if (isCoordKnown(relative->relativeId1)) {
                                        addKnown(key,
                                                knownCoords[relative->relativeId1].x + relative->x,
                                                knownCoords[relative->relativeId1].y + relative->y);
                                        toDelete.push_back(key);
                                }
                }
                for (const string& key: toDelete) {
                        unknownCoords.erase(key);
                }
                if (isCoordKnown(searchedId)) break;
        }
}

Position Coords::getCoords(const string& id) {
        return knownCoords[id];
}