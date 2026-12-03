#ifndef DAY_3_FOGGY_FOREST_SQUARE_H
#define DAY_3_FOGGY_FOREST_SQUARE_H

#include <algorithm>
#include <vector>
#include <iostream>

#define DEBUG

constexpr bool TEST = false;

enum DIRECTION {
    UP, DOWN, LEFT, RIGHT
};

using namespace std;

class Point {
    int x, y;

    public:
    Point(const int x, const int y) : x(x), y(y) {};
    int getX() const { return x; }
    int getY() const { return y; }
    Point offsetU(const int rotation) const { return {x, y-rotation}; }
    Point offsetD(const int rotation) const { return {x, y+rotation}; }
    Point offsetL(const int rotation) const { return {x-rotation, y}; }
    Point offsetR(const int rotation) const { return {x+rotation, y}; }

    bool operator==(const Point &e) const;
    int operator>>(const Point &e) const;
    bool operator^(const Point &e) const;
};

class Edge {


    int x, y;
    int rotation;
    int length;
    const Point *points[4] = {nullptr, nullptr, nullptr, nullptr};

    public:
    Edge(const int x, const int y) : Edge(x, y, 0, 0) {};
    Edge(const int x, const int y, const int rotation, const int length) : x(x), y(y), rotation(rotation), length(length) {};
    void setRotation(const int rotation) { this->rotation = rotation; }
    void setLength(const int length) { this->length = length; }
    void setPoint(DIRECTION dir, const Point *point);
    bool isValid() const;

    int getX() const { return x; }
    int getY() const { return y; }
    int getRotation() const { return rotation; }
    int getLength() const { return length; }
    Point getPosition() const { return {x, y}; }
    const Point *getPoint(const DIRECTION dir) const { return points[dir]; };

    bool operator==(const Edge &e) const;
    bool operator&&(const Edge &e) const;
    bool operator>(const Edge &e) const;
    bool operator<(const Edge &e) const;
    bool operator^(const Edge &e) const;
    bool operator/(const Edge &e) const;
};


class Plane {
    int w, h;
    vector<Point> points;
    vector<vector<Point>> pointTable;
    vector<Edge> edges;
    int squares;

    public:
    Plane (const std::vector<std::vector<char>>& data, int w, int h);

    void countSquares();
    const Point *findPoint(int x, int y) const;
    int getSquares() const { return squares; }
};


#endif //DAY_3_FOGGY_FOREST_SQUARE_H