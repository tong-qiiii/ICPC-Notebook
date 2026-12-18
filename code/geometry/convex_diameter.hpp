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

int n, u, v;
vector<PointI> p;
i128 d2;

i128 area(int i, int k, int j) {
    i128 s = cross(p[i], p[k], p[j]);
    return max(s, -s);
}

void upd(int i, int j) {
    i128 d = dist2(p[i], p[j]);
    if (d > d2) {
        d2 = d;
        u = i;
        v = j;
    }
}

i128 diameter() {
    n = max(0, (int)p.size() - 1);
    u = v = 0;
    d2 = -1;
    if (!n) {
        return d2;
    }
    auto [l, r] = minmax_element(p.begin() + 1, p.end());
    upd(l - p.begin(), r - p.begin());

    int j = 0;
    for (int i = 1; i <= n; i++) {
        int k = i % n + 1;
        if (p[i] == p[k]) {
            continue;
        }
        if (!j) {
            j = k;
        }
        while (j != i) {
            upd(i, j);
            upd(k, j);
            int t = j % n + 1;
            if (area(i, k, t) < area(i, k, j)) {
                break;
            }
            j = t;
        }
    }
    return d2;
}
