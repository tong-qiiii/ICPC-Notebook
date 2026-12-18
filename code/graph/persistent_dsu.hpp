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

struct PDSU {
    int n;
    vector<array<int, 2>> tr;

    PDSU(int n) : n(n), tr(1) {}

    int set(int p, int x, int v, int i = 0) {
        if ((n >> i) == 0) {
            return v;
        }
        int b = x >> i & 1;
        int q = tr.size();
        tr.push_back(tr[p]);
        tr[q][b] = set(tr[p][b], x, v, i + 1);
        return q;
    }

    pair<int, int> find(int r, int x) const {
        int p = r;
        for (int i = 0; p && (n >> i); ++i) {
            p = tr[p][x >> i & 1];
        }
        if (p > 0) {
            return find(r, p);
        }
        return {x, -p};
    }

    int merge(int r, int x, int y) {
        auto [u, a] = find(r, x);
        auto [v, b] = find(r, y);
        if (u == v) {
            return r;
        }
        if (a > b) {
            swap(u, v);
        }
        r = set(r, u, v);
        if (a == b) {
            r = set(r, v, -b - 1);
        }
        return r;
    }
};
