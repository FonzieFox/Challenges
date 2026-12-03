#include "square.h"

#include <cmath>
#include <functional>
#include <iomanip>


Plane::Plane (const std::vector<std::vector<char>>& data, const int w, const int h) {
    this -> w = w;
    this -> h = h;
    squares = 0;
    pointTable.resize(h);
    for (int y = 0; y < h; y++) {
         for (int x = 0; x < w; x++) {
             if (data[x][y] == '#') {
                 points.emplace_back(y, x);
                 pointTable[y].emplace_back(y, x);
             }
        }
    }

#ifdef DEBUG
    cout << "> file loaded into class" << endl;
    cout << "> Points: " << points.size() << endl;
#endif

    const int maxLength = (w < h ? w : h);
    const int maxRotation = maxLength;

#ifdef DEBUG
    cout << "> Max rotation: " << maxRotation << endl;
#endif

    for (Point &p : points) {


        const int x = p.getX(), y = p.getY();
        for (int r = 0; r < maxRotation; r++)
            for (int l = 1; l < maxLength; l++) {
                bool valid = false;
                Edge e = {x, y, r, l};
                if (const Point *foundA = findPoint(x+l, y+r)) {
                    if (const Point *foundB = findPoint(x-r, y+l)) {
                        e.setPoint(RIGHT, foundA);
                        e.setPoint(DOWN, foundB);
                        valid = true;
                    }
                }

                if (const Point *foundA = findPoint(x-l, y-r)) {
                    if (const Point *foundB = findPoint(x+r, y-l)) {
                        e.setPoint(LEFT, foundA);
                        e.setPoint(UP, foundB);
                        valid = true;
                    }
                }

                if (valid)
                    edges.push_back(e);
            }
    }

#ifdef DEBUG
    cout << "> Edges found: " << edges.size() << endl << endl;
#endif


    countSquares();
}

void Plane::countSquares() {
    for (const Edge& eb : edges) {
        for (const Edge& ee : edges) {
            if (eb.getPosition() == ee.getPosition() || eb > ee || eb / ee) continue;
            if (eb && ee) {
                squares++;
            }
        }
    }
}

const Point *Plane::findPoint(const int x, const int y) const {
    if (x < 0 || x >= w || y < 0 || y >= h)
        return nullptr;
    for (const Point &p : pointTable[x]) {
        if (p.getY() < y) continue;
        if (p.getY() > y) return nullptr;
        if (p.getX() == x && p.getY() == y) return &p;
    }
    return nullptr;
}

void Edge::setPoint(const DIRECTION dir, const Point *point) { points[dir] = point; }

bool Edge::isValid() const {
    return (points[UP] && points[LEFT]) || (points[DOWN] && points[RIGHT]);
}

bool Edge::operator&&(const Edge &e) const {
    if (rotation != e.getRotation() || length != e.getLength()) return false;
    if (getPoint(RIGHT) == nullptr || getPoint(DOWN) == nullptr) return false;
    return getPoint(RIGHT) == e.getPoint(UP) && getPoint(DOWN) == e.getPoint(LEFT);
}

bool Edge::operator>(const Edge &e) const {
    return (x > e.getX() + rotation || y > e.getY() - rotation);
}
bool Edge::operator<(const Edge &e) const {
    return (x < e.getX() - rotation || y < e.getY() + rotation);
}

bool Edge::operator^(const Edge &e) const {
    bool isSquare =  this->getPosition()^e.getPosition().offsetU(rotation).offsetR(rotation);
    return isSquare;
}

bool Edge::operator/(const Edge &e) const {
    if (getX() == e.getX() + rotation || getY() == e.getY() - rotation) return true;
    return false;
}


bool Point::operator==(const Point &e) const {
    if (x == e.getX() && y == e.getY()) return true;
    return false;
}

int Point::operator>>(const Point &e) const {
    if (this == &e) return 0;
    if (x == e.getX()) return abs(y - e.getY());
    if (y == e.getY()) return abs(x - e.getX());
    return -1;
}

bool Point::operator^(const Point &e) const {
    const int x1 = x;
    const int y1 = y;
    const int x2 = e.getX();
    const int y2 = e.getY();
    return abs(x1 - x2) == abs(y1 - y2);
}