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
vector<PointD> p, a;
Circle c;
mt19937 rng(random_device{}());

Circle disk(int i, int j) {
    return {a[i] + (a[j] - a[i]) / 2, dist(a[i], a[j]) / 2};
}

Circle through(int i, int j, int k) {
    PointD u = a[j] - a[i], v = a[k] - a[i];
    db s = max(len(u), len(v));
    if (!s) {
        return {a[i], 0};
    }
    u = u / s;
    v = v / s;
    db d = cross(u, v);
    if (!d) {
        Circle t = disk(i, j);
        for (Circle c : {disk(i, k), disk(j, k)}) {
            if (c.r > t.r) {
                t = c;
            }
        }
        return t;
    }
    PointD w = (perp(u) * len2(v) - perp(v) * len2(u)) / (2 * d);
    return {a[i] + w * s, len(w) * s};
}

Circle disk(int i, int j, int k) {
    Circle best{{}, -1};
    for (auto [u, v] : {pair{i, j}, pair{i, k}, pair{j, k}}) {
        Circle t = disk(u, v);
        if (rel(a[i], t) <= 0 && rel(a[j], t) <= 0 && rel(a[k], t) <= 0) {
            if (best.r < 0 || t.r < best.r) {
                best = t;
            }
        }
    }
    if (best.r >= 0) {
        return best;
    }
    return through(i, j, k);
}

Circle mec() {
    n = max(0, (int)p.size() - 1);
    a = p;
    c = {{}, 0};
    if (!n) {
        return c;
    }
    shuffle(a.begin() + 1, a.end(), rng);
    for (int i = 1; i <= n; i++) {
        if (rel(a[i], c) <= 0) {
            continue;
        }
        c = {a[i], 0};
        for (int j = 1; j < i; j++) {
            if (rel(a[j], c) <= 0) {
                continue;
            }
            c = disk(i, j);
            for (int k = 1; k < j; k++) {
                if (rel(a[k], c) > 0) {
                    c = through(i, j, k);
                }
            }
        }
    }
    return c;
}
