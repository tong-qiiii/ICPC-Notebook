#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
using ll = long long;
#endif
#ifndef ull
using ull = unsigned long long;
#endif
#ifndef db
using db = double;
#endif
using i128 = __int128;

struct Point3 {
    db x = 0, y = 0, z = 0;

    Point3 operator+(Point3 b) const {
        return {x + b.x, y + b.y, z + b.z};
    }

    Point3 operator-(Point3 b) const {
        return {x - b.x, y - b.y, z - b.z};
    }

    Point3 operator*(db k) const {
        return {x * k, y * k, z * k};
    }

    Point3 operator/(db k) const {
        return {x / k, y / k, z / k};
    }

    bool operator<(Point3 b) const {
        return tie(x, y, z) < tie(b.x, b.y, b.z);
    }

    bool operator==(Point3 b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

Point3 operator*(db k, Point3 a) {
    return a * k;
}

bool same_point(Point3 a, Point3 b) {
    return !sgn(a.x - b.x) && !sgn(a.y - b.y) && !sgn(a.z - b.z);
}

db dot(Point3 a, Point3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Point3 cross(Point3 a, Point3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

db len2(Point3 a) {
    return dot(a, a);
}

db len(Point3 a) {
    return hypot(a.x, a.y, a.z);
}

db dist2(Point3 a, Point3 b) {
    return len2(a - b);
}

db dist(Point3 a, Point3 b) {
    return len(a - b);
}

Point3 unit(Point3 a) {
    return a / len(a);
}

db angle(Point3 a, Point3 b) {
    a = unit(a);
    b = unit(b);
    return atan2(len(cross(a, b)), dot(a, b));
}

bool collinear(Point3 a, Point3 b, Point3 c) {
    return !sgn(len(cross(b - a, c - a)));
}

bool coplanar(Point3 a, Point3 b, Point3 c, Point3 d) {
    return !sgn(dot(b - a, cross(c - a, d - a)));
}

struct Line3 {
    Point3 p, v;

    static Line3 through(Point3 a, Point3 b) {
        return {a, b - a};
    }
};

struct Plane {
    Point3 p, n;

    static Plane through(Point3 a, Point3 b, Point3 c) {
        return {a, cross(b - a, c - a)};
    }
};

db dist(Point3 q, Line3 l) {
    return len(cross(q - l.p, l.v)) / len(l.v);
}

db dist(Point3 q, Plane p) {
    return abs(dot(q - p.p, p.n)) / len(p.n);
}

pair<Point3, db> foot(Point3 q, Line3 l) {
    return {l.p + l.v * (dot(q - l.p, l.v) / len2(l.v)), dist(q, l)};
}

pair<Point3, db> foot(Point3 q, Plane p) {
    return {q - p.n * (dot(q - p.p, p.n) / len2(p.n)), dist(q, p)};
}

enum class LP { PARALLEL, ON, INTERSECT };

LP rel(Line3 l, Plane p) {
    if (sgn(dot(l.v, p.n))) {
        return LP::INTERSECT;
    }
    if (!sgn(dot(l.p - p.p, p.n))) {
        return LP::ON;
    }
    return LP::PARALLEL;
}

optional<Point3> inter(Line3 l, Plane p) {
    if (rel(l, p) != LP::INTERSECT) {
        return nullopt;
    }
    return l.p + l.v * (dot(p.p - l.p, p.n) / dot(l.v, p.n));
}

db angle(Line3 a, Line3 b) {
    db t = angle(a.v, b.v);
    return min(t, PI - t);
}

db angle(Plane a, Plane b) {
    db t = angle(a.n, b.n);
    return min(t, PI - t);
}

Point3 rotate(Point3 v, Point3 axis, db rad) {
    Point3 u = unit(axis);
    db c = cos(rad), s = sin(rad);
    return v * c + cross(u, v) * s + u * (dot(u, v) * (1 - c));
}
