#ifndef DAY_6_OBSCURED_AIRFIELD_GRID_H
#define DAY_6_OBSCURED_AIRFIELD_GRID_H

#include <utility>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

enum direction {
    CENTER,
    UP,
    DOWN,
    LEFT,
    RIGHT
};


class Cell {
    int values[5]{0,0,0,0,0};
    vector<int> unorderedValues;
    bool used = false;

    public:
    Cell() = default;
    Cell(const vector<int>& values) { unorderedValues = values; };

    void pushValue(const int val) {unorderedValues.push_back(val); };
    int value() const { return unorderedValues[CENTER]; };
    int getValue(const direction dir) const { return values[dir]; };
    void setValue(const direction dir, const int value) { values[dir] = value; };
    int* get() { return values; };
    vector<int> getUnordered() const { return unorderedValues; };
    void use() { used = true; };
    void unuse() { used = false; };
    bool isUsed() const { return used; };
};

class Grid {
    vector<Cell> cells;
    vector<vector<Cell*>> grid;

public:
    Grid() = default;
    Grid(vector<Cell> data) : cells(std::move(data)) {};

    void fixConnections();
    void createGrid();

    void add(const Cell& cell) { cells.push_back(cell); }
    vector<Cell>* findConnecting(int a, int b);
    int getCenter() const { return grid[grid.size()/2 + (grid.size()/2)%2][grid.size()/2 + (grid.size()/2)%2]->value(); };

};


#endif
