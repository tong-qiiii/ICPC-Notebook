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

struct Tangent {
    PointD a, b;
    LineD l;
    bool inner;
};

struct Tangents {
    int cnt;
    vector<Tangent> t;
};

Tangents tangent(PointD p, Circle c) {
    Tangents ans{0, {{}}};
    PointD v = p - c.o;
    db d = len(v);
    int s = sgn(d - c.r);
    if (!d || s < 0) {
        return ans;
    }
    v = v / d;
    db x = c.r / d, y = 0;
    if (s > 0) {
        y = sqrt(max(0.0, (1 - x) * (1 + x)));
    } else {
        x = 1;
    }
    for (int k : {-1, 1}) {
        PointD n = v * x + perp(v) * (k * y);
        PointD q = c.o + n * c.r;
        ans.t.push_back({p, q, {q, perp(n)}, false});
        ans.cnt++;
        if (!s) {
            break;
        }
    }
    return ans;
}

Tangents tangent(Circle a, Circle b) {
    Tangents ans{0, {{}}};
    PointD v = b.o - a.o;
    db d = len(v);
    if (!sgn(d)) {
        if (!sgn(a.r - b.r)) {
            ans.cnt = -1;
        }
        return ans;
    }
    v = v / d;
    for (int s : {1, -1}) {
        db r = a.r - s * b.r;
        int z = sgn(d - abs(r));
        if (z < 0) {
            continue;
        }
        db x = clamp(r / d, -1.0, 1.0);
        db y = 0;
        if (z > 0) {
            y = sqrt(max(0.0, (1 - x) * (1 + x)));
        } else {
            x = 1;
            if (r < 0) {
                x = -1;
            }
        }
        for (int k : {-1, 1}) {
            PointD n = v * x + perp(v) * (k * y);
            PointD p = a.o + n * a.r, q = b.o + n * (s * b.r);
            ans.t.push_back({p, q, {p, perp(n)}, s < 0});
            ans.cnt++;
            if (!z) {
                break;
            }
        }
    }
    return ans;
}
