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

struct Circle {
    PointD o;
    db r;
};

struct Hit {
    int cnt;
    vector<PointD> p;
};

enum CircleRel { CONTAIN, INTAN, SECANT, EXTAN, SEPARATE, SAME };

int rel(PointD p, Circle c) {
    return sgn(dist(p, c.o) - c.r);
}

int rel(LineD l, Circle c) {
    return sgn(dist(c.o, l) - c.r);
}

CircleRel rel(Circle a, Circle b) {
    db d = dist(a.o, b.o);
    if (!sgn(d) && !sgn(a.r - b.r)) {
        return SAME;
    }
    int x = sgn(d - a.r - b.r);
    int y = sgn(d - abs(a.r - b.r));
    if (x > 0) {
        return SEPARATE;
    }
    if (!x) {
        return EXTAN;
    }
    if (y < 0) {
        return CONTAIN;
    }
    if (!y) {
        return INTAN;
    }
    return SECANT;
}

Hit inter(LineD l, Circle c) {
    auto [p, d] = foot(c.o, l);
    int s = sgn(d - c.r);
    if (s > 0) {
        return {0, {{}}};
    }
    if (!s) {
        return {1, {{}, p}};
    }
    PointD v = unit(l.v) * sqrt(max(0.L, (c.r - d) * (c.r + d)));
    return {2, {{}, p - v, p + v}};
}

Hit inter(Circle a, Circle b) {
    auto s = rel(a, b);
    if (s == SAME) {
        if (a.r == 0 || b.r == 0) {
            return {1, {{}, a.o}};
        }
        return {-1, {{}}};
    }
    if (s == SEPARATE || s == CONTAIN) {
        return {0, {{}}};
    }
    PointD v = b.o - a.o;
    db d = len(v);
    db x = (d + (a.r - b.r) * (a.r + b.r) / d) / 2;
    PointD p = a.o + v * (x / d);
    if (s != SECANT) {
        return {1, {{}, p}};
    }
    PointD w = perp(v) * (sqrt(max(0.0, (a.r - x) * (a.r + x))) / d);
    return {2, {{}, p - w, p + w}};
}

db area(Circle a, Circle b) {
    db d = dist(a.o, b.o);
    db r = min(a.r, b.r), R = max(a.r, b.r);
    if (d >= r + R || r == 0) {
        return 0;
    }
    if (d <= R - r) {
        return PI * r * r;
    }
    db x = (d + (r - R) * (r + R) / d) / 2;
    db y = d - x, h = sqrt(max(0.0, (r - x) * (r + x)));
    return clamp(r * r * atan2(h, x) + R * R * atan2(h, y) - d * h, 0.0, PI * r * r);
}

optional<Circle> circle(PointD a, PointD b, PointD c) {
    auto t = tri(a, b, c);
    if (!t) {
        return nullopt;
    }
    return Circle{t->o, t->R};
}
