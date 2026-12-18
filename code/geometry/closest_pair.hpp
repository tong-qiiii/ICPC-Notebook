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
vector<int> a, t;
i128 d2;

bool cmp(int i, int j) {
    return tie(p[i].y, p[i].x) < tie(p[j].y, p[j].x);
}

void upd(int i, int j) {
    i128 d = dist2(p[i], p[j]);
    if (d2 < 0 || d < d2) {
        d2 = d;
        u = i;
        v = j;
    }
}

void dfs(int l, int r) {
    if (l == r) {
        return;
    }
    int m = l + (r - l) / 2;
    ll x = p[a[m]].x;
    dfs(l, m);
    dfs(m + 1, r);
    merge(a.begin() + l, a.begin() + m + 1, a.begin() + m + 1, a.begin() + r + 1, t.begin() + l, cmp);
    copy(t.begin() + l, t.begin() + r + 1, a.begin() + l);

    int k = 0;
    for (int i = l; i <= r; i++) {
        int j = a[i];
        i128 dx = (i128)p[j].x - x;
        if (dx * dx >= d2) {
            continue;
        }
        for (int h = k; h >= 1; h--) {
            i128 dy = (i128)p[j].y - p[t[h]].y;
            if (dy * dy >= d2) {
                break;
            }
            upd(j, t[h]);
        }
        t[++k] = j;
    }
}

i128 closest() {
    n = max(0, (int)p.size() - 1);
    u = v = 0;
    d2 = -1;
    a.resize(n + 1);
    t.assign(n + 1, 0);
    iota(a.begin(), a.end(), 0);
    if (n < 2) {
        return d2;
    }
    upd(1, 2);
    sort(a.begin() + 1, a.end(), [](int i, int j) {
        return p[i] < p[j];
    });
    dfs(1, n);
    return d2;
}
