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
vector<vector<pair<int, ll>>> g;
vector<int> siz;
vector<ll> down, up, ans;

void dfs1(int u, int p) {
    siz[u] = 1;
    for (auto [v, w] : g[u]) {
        if (v == p) {
            continue;
        }
        dfs1(v, u);
        siz[u] += siz[v];
        down[u] += down[v] + siz[v] * w;
    }
}

void dfs2(int u, int p) {
    ans[u] = down[u] + up[u];
    for (auto [v, w] : g[u]) {
        if (v == p) {
            continue;
        }
        up[v] = ans[u] - (down[v] + siz[v] * w);
        up[v] += (n - siz[v]) * w;
        dfs2(v, u);
    }
}

void reroot_distance(int root = 1) {
    siz.assign(n + 1, 0);
    down.assign(n + 1, 0);
    up.assign(n + 1, 0);
    ans.assign(n + 1, 0);
    if (n == 0) {
        return;
    }
    dfs1(root, 0);
    dfs2(root, 0);
}
