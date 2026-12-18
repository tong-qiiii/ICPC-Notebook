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

using ld = long double;
enum LineRel { PARALLEL, COINCIDENT, INTERSECT };
enum SegRel { DISJOINT, TOUCH, PROPER, OVERLAP };

template<class T>
auto diff(Point<T> a, Point<T> b = {}) {
    using W = typename Point<T>::W;
    return Point<W>{(W)a.x - b.x, (W)a.y - b.y};
}

template<class T>
struct Line {
    using P = Point<T>;
    P p, v;

    static Line through(P a, P b) {
        return {a, b - a};
    }

    PointD at(ld t) const {
        return {(db)(p.x + v.x * t), (db)(p.y + v.y * t)};
    }

    friend bool deg(Line l) {
        return !sgn(len(l.v));
    }

    friend auto eval(Line l, P q) {
        return cross(diff(l.v), diff(q, l.p));
    }

    friend int side(Line l, P q) {
        return sgn(eval(l, q));
    }

    friend int side(Line l, P a, P b) {
        return side(l, a) * side(l, b);
    }

    friend bool on(P q, Line l) {
        return !side(l, q);
    }

    friend LineRel rel(Line a, Line b) {
        if (sgn(cross(a.v, b.v))) {
            return INTERSECT;
        }
        if (on(b.p, a)) {
            return COINCIDENT;
        }
        return PARALLEL;
    }

    friend PointD inter(Line a, Line b) {
        return a.at((ld)eval(b, a.p) / cross(a.v, b.v));
    }

    friend ld dist(P q, Line l) {
        return fabsl(eval(l, q)) / len(l.v);
    }

    friend pair<PointD, ld> foot(P q, Line l) {
        ld t = (ld)dot(diff(q, l.p), diff(l.v)) / len2(l.v);
        return {l.at(t), dist(q, l)};
    }

    friend PointD mirror(P q, Line l) {
        PointD h = foot(q, l).first;
        return {2 * h.x - q.x, 2 * h.y - q.y};
    }
};

template<class T>
struct Seg {
    using P = Point<T>;
    using W = typename P::W;
    P a, b;

    friend bool deg(Seg s) {
        return same_point(s.a, s.b);
    }

    static int overlap(T a, T b, T c, T d) {
        return sgn((W)min(max(a, b), max(c, d)) - max(min(a, b), min(c, d)));
    }

    friend SegRel rel(Seg s, Seg t) {
        auto [a, b] = s;
        auto [c, d] = t;
        if (deg(s)) {
            b = a;
        }
        if (deg(t)) {
            d = c;
        }
        int x = overlap(a.x, b.x, c.x, d.x);
        int y = overlap(a.y, b.y, c.y, d.y);
        if (x < 0 || y < 0) {
            return DISJOINT;
        }
        int u = orient(a, b, c), v = orient(a, b, d);
        int w = orient(c, d, a), z = orient(c, d, b);
        if (u * v > 0 || w * z > 0) {
            return DISJOINT;
        }
        if (u * v < 0 && w * z < 0) {
            return PROPER;
        }
        if (!u && !v && !w && !z && (x || y)) {
            return OVERLAP;
        }
        return TOUCH;
    }

    friend bool on(P q, Seg s, bool strict = false) {
        if (strict && (same_point(q, s.a) || same_point(q, s.b))) {
            return false;
        }
        return rel({q, q}, s);
    }

    friend pair<PointD, ld> foot(P q, Seg s) {
        auto [a, b] = s;
        auto u = diff(b, a), v = diff(q, a), w = diff(q, b);
        ld x = u.x, y = u.y;
        if (deg(s) || x * v.x + y * v.y <= 0) {
            return {{(db)a.x, (db)a.y}, dist(q, a)};
        }
        if (x * w.x + y * w.y >= 0) {
            return {{(db)b.x, (db)b.y}, dist(q, b)};
        }
        ld d = hypotl(x, y), h = cross(u, v) / d;
        return {{(db)(q.x + y / d * h), (db)(q.y - x / d * h)}, abs(h)};
    }

    friend ld dist(P q, Seg s) {
        return foot(q, s).second;
    }
};

using LineI = Line<ll>;
using LineD = Line<db>;
using SegI = Seg<ll>;
using SegD = Seg<db>;

LineD toD(LineI l) {
    return {toD(l.p), toD(l.v)};
}

SegD toD(SegI s) {
    return {toD(s.a), toD(s.b)};
}
