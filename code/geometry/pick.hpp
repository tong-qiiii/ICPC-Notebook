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

ull gap(ll a, ll b) {
    return (i128)max(a, b) - min(a, b);
}

i128 grid(PointI a, PointI b) {
    return (i128)gcd(gap(a.x, b.x), gap(a.y, b.y)) + 1;
}

i128 border(const vector<PointI> &p) {
    int n = (int)p.size() - 1;
    i128 b = 0;
    for (int i = 1; i <= n; i++) {
        b += grid(p[i], p[i % n + 1]) - 1;
    }
    return b;
}

i128 pick(const vector<PointI> &p) {
    i128 s = area2(p), b = border(p);
    if (!s) {
        return 0;
    }
    if (s < 0) {
        return 1 - (s + b) / 2;
    }
    return 1 + (s - b) / 2;
}
