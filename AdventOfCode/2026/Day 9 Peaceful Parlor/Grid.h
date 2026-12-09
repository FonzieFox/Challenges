#ifndef DAY_9_PEACEFUL_PARLOR_GRID_H
#define DAY_9_PEACEFUL_PARLOR_GRID_H

#include <utility>
#include <vector>
#include <map>
#include <string>
#include <algorithm>

using namespace std;

constexpr char OBSTRUCTION = '#';
constexpr char DAMAGED = '.';
constexpr char VERTICAL = '|';
constexpr char HORIZONTAL = '-';
constexpr char CORNER_TL = 'F';
constexpr char CORNER_TR = '7';
constexpr char CORNER_BL = 'L';
constexpr char CORNER_BR = 'J';

enum sideState {
    CONNECTED,
    UNKNOWN,
    BLOCKED
};

class Cell {
    char type;
    int cost;
public:
    Cell(char type);
    Cell(const char type, const int cost) : type(type), cost(cost) {}
    char getType() const { return type; }
    const char* getTypeRef() const { return &type; }
    int getCost() const { return cost; }
};


struct Position {
    int x;
    int y;
};

class Grid {
    vector<vector<Cell*>> cells;
    long long cost = 0;
    int width = 0;
    int height = 0;

    map<char, Cell*> cellRefs = {
        {OBSTRUCTION, new Cell(OBSTRUCTION)},
        {DAMAGED, new Cell(DAMAGED)},
        {VERTICAL, new Cell(VERTICAL)},
        {HORIZONTAL, new Cell(HORIZONTAL)},
        {CORNER_TL, new Cell(CORNER_TL)},
        {CORNER_TR, new Cell(CORNER_TR)},
        {CORNER_BL, new Cell(CORNER_BL)},
        {CORNER_BR, new Cell(CORNER_BR)}
    };

    map<string, vector<char>> allowedFromSide = {
        {"L", {HORIZONTAL, CORNER_TL, CORNER_BL}},
        {"R", {HORIZONTAL, CORNER_TR, CORNER_BR}},
        {"U", {VERTICAL, CORNER_TL, CORNER_TR}},
        {"D", {VERTICAL, CORNER_BL, CORNER_BR}},
        {"LX", {OBSTRUCTION, VERTICAL, CORNER_TR, CORNER_BR}},
        {"RX", {OBSTRUCTION, VERTICAL, CORNER_TL, CORNER_BL}},
        {"UX", {OBSTRUCTION, HORIZONTAL, CORNER_BL, CORNER_BR}},
        {"DX", {OBSTRUCTION, HORIZONTAL, CORNER_TL, CORNER_TR}}
    };

public:
    Grid() = default;
    Grid(vector<vector<Cell*>> cells) : cells(std::move(cells)) {}

    void process();
    Cell* getPossibleCell(int x, int y) const;

    void setData(vector<vector<Cell*>> cells) { this->cells = std::move(cells); }
    long long getCost() const { return cost; }
    Cell* getCell(const int x, const int y) const { return cells[y][x]; }
    Cell* getCellRef(const char c) const { return cellRefs.at(c); };
    bool isSideBlocked(const string& side, int x, int y) const;
    bool isSideConnected(const string& side, int x, int y) const;
    bool isCellDamaged(int x, int y) const;
    sideState getSideState(const string& side, int x, int y) const;

    static bool contains(auto* v, auto* value) { return find(v->begin(), v->end(), *value) != v->end(); }



};


#endif