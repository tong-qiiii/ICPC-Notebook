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

int n, s, t;
ll len;
vector<vector<pair<int, ll>>> g;

void add(int u, int v, ll w = 1) {
    g[u].push_back({v, w});
    g[v].push_back({u, w});
}

pair<ll, int> dfs(int u, int p) {
    ll best = 0;
    int id = u;
    for (auto [v, w] : g[u]) {
        if (v == p) {
            continue;
        }
        auto [d, k] = dfs(v, u);
        d += w;
        if (best + d > len) {
            len = best + d;
            s = id;
            t = k;
        }
        if (d > best) {
            best = d;
            id = k;
        }
    }
    return {best, id};
}

void diameter() {
    len = 0;
    s = t = 0;
    if (n == 0) {
        return;
    }
    s = t = 1;
    dfs(1, 0);
}
