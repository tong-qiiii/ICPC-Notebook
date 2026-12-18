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
vector<vector<int>> g;
vector<int> siz, mx, ans;

void add(int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
}

void dfs(int u, int p) {
    siz[u] = 1;
    for (int v : g[u]) {
        if (v == p) {
            continue;
        }
        dfs(v, u);
        siz[u] += siz[v];
        mx[u] = max(mx[u], siz[v]);
    }
    mx[u] = max(mx[u], n - siz[u]);
    if (mx[u] <= n / 2) {
        ans.push_back(u);
    }
}

void centroids() {
    siz.assign(n + 1, 0);
    mx.assign(n + 1, 0);
    ans.assign(1, 0);
    if (n == 0) {
        return;
    }
    dfs(1, 0);
}
