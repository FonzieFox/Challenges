#ifndef DAY_3_FOGGY_FOREST_SQUARE_H
#define DAY_3_FOGGY_FOREST_SQUARE_H


#include <algorithm>
#include <vector>

using namespace std;

class Point {
    int x, y;

    public:
    Point(const int x, const int y) : x(x), y(y) {};
    int getX() const { return x; }
    int getY() const { return y; }

    bool operator==(const Point &e) const;
    int operator>>(const Point &e) const;
    bool operator^(const Point &e) const;
};

class Edge {
    int x, y;
    vector<Point> pointsU;
    vector<Point> pointsD;
    vector<Point> pointsL;
    vector<Point> pointsR;

    public:
    Edge(const int x, const int y) : x(x), y(y) {};
    void addPointU(Point p);
    void addPointD(Point p);
    void addPointL(Point p);
    void addPointR(Point p);

    int getX() const { return x; }
    int getY() const { return y; }
    Point getPoint() const { return {x, y}; }

    bool operator==(const Edge &e) const;
    bool operator!=(const Edge &e) const {return !(*this == e);};
    bool operator>(const Edge &e) const;
    bool operator^(const Edge &e) const;
    bool operator/(const Edge &e) const;
};


class Plane {
    int w, h;
    vector<Point> points;
    vector<Edge> edges;
    int squares;

    public:
    Plane (const std::vector<std::vector<char>>& data, int w, int h);

    void countSquares();
    int getSquares() const { return squares; }
};


#endif //DAY_3_FOGGY_FOREST_SQUARE_H