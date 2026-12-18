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

struct WeightedDSU {
    vector<int> fa, siz;
    vector<i128> dis;

    WeightedDSU(int n = 0) : fa(n + 1), siz(n + 1, 1), dis(n + 1) {
        iota(fa.begin(), fa.end(), 0);
    }

    void init(int n) {
        fa.resize(n + 1);
        iota(fa.begin(), fa.end(), 0);
        siz.assign(n + 1, 1);
        dis.assign(n + 1, 0);
    }

    int find(int u) {
        if (fa[u] == u) {
            return u;
        }
        int p = fa[u];
        fa[u] = find(p);
        dis[u] += dis[p];
        return fa[u];
    }

    bool merge(int u, int v, ll w) {
        int fu = find(u);
        int fv = find(v);
        if (fu == fv) {
            return dis[v] - dis[u] == w;
        }
        i128 d = (i128)w + dis[u] - dis[v];
        if (siz[fu] < siz[fv]) {
            swap(fu, fv);
            d = -d;
        }
        fa[fv] = fu;
        dis[fv] = d;
        siz[fu] += siz[fv];
        return true;
    }

    bool same(int u, int v) {
        return find(u) == find(v);
    }

    i128 diff(int u, int v) {
        find(u);
        find(v);
        return dis[v] - dis[u];
    }

    int size(int u) {
        return siz[find(u)];
    }
};
