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

using db = double;
const db EPS = 1e-9, PI = acos(-1.0);

int sgn(long double x) {
    return (x > EPS) - (x < -EPS);
}

template<class T>
struct Point {
    using W = conditional_t<is_integral_v<T>, i128, T>;
    using R = conditional_t<is_integral_v<T>, long double, T>;
    T x = 0, y = 0;

    Point operator+(Point b) const {
        return {x + b.x, y + b.y};
    }

    Point operator-(Point b) const {
        return {x - b.x, y - b.y};
    }

    Point operator*(T k) const {
        return {x * k, y * k};
    }

    Point operator/(T k) const {
        return {x / k, y / k};
    }

    friend Point operator*(T k, Point a) {
        return a * k;
    }

    bool operator<(Point b) const {
        return tie(x, y) < tie(b.x, b.y);
    }

    bool operator==(Point b) const {
        return x == b.x && y == b.y;
    }

    friend bool same_point(Point a, Point b) {
        return !sgn((W)a.x - b.x) && !sgn((W)a.y - b.y);
    }

    friend W dot(Point a, Point b) {
        return (W)a.x * b.x + (W)a.y * b.y;
    }

    friend W cross(Point a, Point b) {
        return (W)a.x * b.y - (W)a.y * b.x;
    }

    friend W cross(Point a, Point b, Point c) {
        return ((W)b.x - a.x) * ((W)c.y - a.y)
             - ((W)b.y - a.y) * ((W)c.x - a.x);
    }

    friend int orient(Point a, Point b, Point c) {
        return sgn(cross(a, b, c));
    }

    friend W len2(Point a) {
        return dot(a, a);
    }

    friend W norm(Point a) {
        return len2(a);
    }

    friend W dist2(Point a, Point b) {
        W x = (W)a.x - b.x, y = (W)a.y - b.y;
        return x * x + y * y;
    }

    friend R dist(Point a, Point b) {
        R x = (W)a.x - b.x, y = (W)a.y - b.y;
        return hypot(x, y);
    }

    friend R len(Point a) {
        return dist(a, {});
    }

    friend Point perp(Point a) {
        return {-a.y, a.x};
    }

    friend R angle(Point a, Point b) {
        if constexpr (is_floating_point_v<T>) {
            a = a / max(abs(a.x), abs(a.y));
            b = b / max(abs(b.x), abs(b.y));
        }
        return atan2(abs((R)cross(a, b)), (R)dot(a, b));
    }
};

using PointI = Point<ll>;
using PointD = Point<db>;

bool same_point(PointD a, PointD b);

PointD toD(PointI a) {
    return {(db)a.x, (db)a.y};
}

PointD unit(PointD a) {
    return a / len(a);
}

PointD rotate(PointD a, db rad) {
    return a * cos(rad) + perp(a) * sin(rad);
}
