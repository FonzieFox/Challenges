#ifndef DAY_7_LAVA_FLOWS_COORDS_H
#define DAY_7_LAVA_FLOWS_COORDS_H

#include <string>
#include <utility>
#include <variant>
#include <vector>
#include <map>

using namespace std;

struct Position {
    int x, y;
};

class Coords {

    struct MiddleCoord {
        string relativeId1;
        string relativeId2;
    };

    struct RelativeCoord {
        int x, y;
        string relativeId1;
    };

    using CoordType = variant<
        MiddleCoord,
        RelativeCoord
    >;

    map<string, CoordType> unknownCoords;
    map<string, Position> knownCoords;
    string searchedId;

    public:
    Coords(string id) : searchedId(std::move(id)) {};

    void process();

    void addUnknownMiddle(const string& id, const string &relativeId1, const string &relativeId2);
    void addUnknownRelative(const string& id, int x, int y, const string &relativeId);
    void addKnown(const string& id, int x, int y);
    void moveToKnown(const string& id, int x, int y);

    bool isCoordKnown(const string& id) const;

    Position getCoords(const string& id);

};


#endif