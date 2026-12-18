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

const ll NEG = LLONG_MIN / 4;
int n, k;
vector<vector<int>> g;
vector<ll> w, dp;
vector<vector<ll>> f;

void add(int u, int v) {
    int a = (int)f[u].size() - 1;
    int b = (int)f[v].size() - 1;
    int s = min(k, a + b);
    f[u].resize(s + 1, NEG);
    for (int j = s; j >= 2; j--) {
        for (int t = max(1, j - a); t <= min(b, j - 1); t++) {
            if (f[u][j - t] != NEG && f[v][t] != NEG) {
                f[u][j] = max(f[u][j], f[u][j - t] + f[v][t]);
            }
        }
    }
    vector<ll>().swap(f[v]);
}

void dfs(int u, int p) {
    f[u] = {0, w[u]};
    for (int v : g[u]) {
        if (v == p) {
            continue;
        }
        dfs(v, u);
        add(u, v);
    }
}

void tree_knapsack(int root = 1) {
    f = vector<vector<ll>>(n + 1);
    dp = vector<ll>(1, 0);
    if (n > 0 && k > 0) {
        dfs(root, 0);
        dp.swap(f[root]);
    }
    dp.resize(k + 1, NEG);
}
