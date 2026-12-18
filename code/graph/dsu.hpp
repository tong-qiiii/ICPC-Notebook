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

struct DSU {
    vector<int> fa, siz;

    DSU(int n = 0) : fa(n + 1), siz(n + 1, 1) {
        iota(fa.begin(), fa.end(), 0);
    }

    void init(int n) {
        fa.resize(n + 1);
        iota(fa.begin(), fa.end(), 0);
        siz.assign(n + 1, 1);
    }

    int find(int u) {
        if (fa[u] == u) {
            return u;
        }
        return fa[u] = find(fa[u]);
    }

    bool merge(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v) {
            return false;
        }
        if (siz[u] < siz[v]) {
            swap(u, v);
        }
        fa[v] = u;
        siz[u] += siz[v];
        return true;
    }

    bool same(int u, int v) {
        return find(u) == find(v);
    }

    int size(int u) {
        return siz[find(u)];
    }
};
