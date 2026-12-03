#include "square.h"


Plane::Plane (const std::vector<std::vector<char>>& data, const int w, const int h) {
    this -> w = w;
    this -> h = h;
    squares = 0;

    for (int x = 0; x < w; x++) {
        for (int y = 0; y < h; y++) {
            if (data[x][y] == '#') points.emplace_back(x, y);
        }
    }

    for (Point &p : points) {
        edges.emplace_back(p.getX(), p.getY());
    }

    for (Edge &e : edges) {
        for (Point &p : points) {
            if (e.getX() == p.getX()) {
                if (e.getY() > p.getY()) e.addPointU(p);
                else if (e.getY() < p.getY()) e.addPointD(p);
            }
            if (e.getY() == p.getY()) {
                if (e.getX() > p.getX()) e.addPointL(p);
                else if (e.getX() < p.getX()) e.addPointR(p);
            }
        }
    }

    countSquares();
}

void Plane::countSquares() {
    for (const Edge& eb : edges) {
        for (const Edge& ee : edges) {
            if (eb.getPoint() == ee.getPoint() || eb > ee || eb / ee) continue;
            if (eb == ee) {
                if (eb^ee) squares++;
            }
        }
    }
}

void Edge::addPointU(const Point p) { pointsU.push_back(p); }
void Edge::addPointD(const Point p) { pointsD.push_back(p); }
void Edge::addPointL(const Point p) { pointsL.push_back(p); }
void Edge::addPointR(const Point p) { pointsR.push_back(p); }

bool Edge::operator==(const Edge &e) const {
    bool result = false;
    for (Point pb : pointsD) {
        for (Point pe : e.pointsL) {
            if (pb == pe && pb^pe) {
                result = true;
                break;
            }
            if (result) break;
        }
    }
    if (result) {
        result = false;
        for (Point pb : pointsR) {
            for (Point pe : e.pointsU) {
                if (pb == pe && pb^pe) {
                    result = true;
                    break;
                }
                if (result) break;
            }
        }
    }

    return result;
}

bool Edge::operator>(const Edge &e) const {
    return (x > e.getX() || y > e.getY());
}

bool Edge::operator^(const Edge &e) const {
    return this->getPoint()^e.getPoint();
}

bool Edge::operator/(const Edge &e) const {
    if (getX() == e.getX() || getY() == e.getY()) return true;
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