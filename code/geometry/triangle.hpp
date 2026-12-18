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

struct Tri {
    PointD o, i, h;
    db R, r;
};

db area(PointD a, PointD b, PointD c) {
    return abs(cross(a, b, c)) / 2;
}

optional<Tri> tri(PointD a, PointD b, PointD c) {
    PointD u = b - a, v = c - a;
    db d = cross(u, v);
    if (!sgn(d)) {
        return nullopt;
    }

    db y = len(v), z = len(u), p = dist(b, c) + y + z;
    PointD t = perp(u) * (dot(v, c - b) / d);
    PointD w = (u + t) / 2;
    PointD i = a + u * (y / p) + v * (z / p);
    return Tri{a + w, i, c - t, len(w), abs(d) / p};
}
