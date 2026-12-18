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

enum Pos { OUT, ON, IN };

template<class T>
auto area2(const vector<Point<T>> &p) {
    typename Point<T>::W s = 0;
    for (int i = 3; i < (int)p.size(); i++) {
        s += cross(p[1], p[i - 1], p[i]);
    }
    return s;
}

template<class T>
ld area(const vector<Point<T>> &p) {
    return fabsl(area2(p)) / 2;
}

template<class T>
optional<PointD> center(const vector<Point<T>> &p) {
    typename Point<T>::W s = 0;
    ld x = 0, y = 0;
    for (int i = 3; i < (int)p.size(); i++) {
        auto a = diff(p[i - 1], p[1]), b = diff(p[i], p[1]);
        auto d = cross(a, b);
        s += d;
        x += (ld)d * (a.x + b.x);
        y += (ld)d * (a.y + b.y);
    }
    if (!sgn(s)) {
        return nullopt;
    }
    return PointD{(db)(p[1].x + x / (3.L * s)), (db)(p[1].y + y / (3.L * s))};
}

template<class T>
Pos pos(const vector<Point<T>> &p, Point<T> q) {
    int n = (int)p.size() - 1;
    bool in = false;
    for (int i = 1; i <= n; i++) {
        auto a = p[i], b = p[i % n + 1];
        if (on(q, Seg<T>{a, b})) {
            return ON;
        }
        if (a.y > b.y) {
            swap(a, b);
        }
        if (a.y <= q.y && q.y < b.y && cross(a, b, q) > 0) {
            in = !in;
        }
    }
    if (in) {
        return IN;
    }
    return OUT;
}
