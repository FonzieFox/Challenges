#ifndef DAY_7_LAVA_FLOWS_COORDS_H
#define DAY_7_LAVA_FLOWS_COORDS_H

#include <string>
#include <utility>
#include <variant>
#include <map>
#include <iostream>
#include <vector>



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
        RelativeCoord,
        Position
    >;

    map<string, CoordType> items;
    map<string, string> duplicates;
    string searchedId;

    public:
    Coords(string id);

    void addMiddle(const string& id, const string &relativeId1, const string &relativeId2);
    void addRelative(const string& id, int x, int y, const string &relativeId);
    void addKnown(const string& id, int x, int y);

    void removeDuplicates();

    Position getCoords(const string& id);
    string getSearchedId() { return searchedId; };
};


#endif