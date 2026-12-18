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

int n;
vector<PointI> p;

i128 val(int i, int k, int j, bool cr = false) {
    if (cr) {
        i128 s = cross(p[i], p[k], p[j]);
        return max(s, -s);
    }
    Point<i128> a{(i128)p[k].x - p[i].x, (i128)p[k].y - p[i].y};
    Point<i128> b{(i128)p[j].x - p[i].x, (i128)p[j].y - p[i].y};
    return dot(a, b);
}

long double rect() {
    n = max(0, (int)p.size() - 1);
    if (n < 3) {
        return 0;
    }
    int s = 1;
    while (s <= n && p[s] == p[s % n + 1]) {
        s++;
    }
    if (s > n) {
        return 0;
    }

    int h = 1, l = 1, r = 1, k = s % n + 1;
    for (int j = 2; j <= n; j++) {
        if (val(s, k, j, true) > val(s, k, h, true)) {
            h = j;
        }
        if (val(s, k, j) < val(s, k, l)) {
            l = j;
        }
        if (val(s, k, j) > val(s, k, r)) {
            r = j;
        }
    }
    if (!val(s, k, h, true)) {
        return 0;
    }

    long double ans = numeric_limits<long double>::infinity();
    for (int i = s; i <= n; i++) {
        k = i % n + 1;
        if (p[i] == p[k]) {
            continue;
        }
        while (val(i, k, h % n + 1, true) >= val(i, k, h, true)) {
            h = h % n + 1;
        }
        while (val(i, k, l % n + 1) <= val(i, k, l)) {
            l = l % n + 1;
        }
        while (val(i, k, r % n + 1) >= val(i, k, r)) {
            r = r % n + 1;
        }
        long double w = val(i, k, r) - val(i, k, l);
        long double hgt = val(i, k, h, true);
        ans = min(ans, w * hgt / dist2(p[i], p[k]));
    }
    return ans;
}
