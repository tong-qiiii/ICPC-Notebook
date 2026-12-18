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

int n, lg;
vector<vector<int>> g, fa;
vector<int> dep;

void add(int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
}

void dfs(int u, int p) {
    dep[u] = dep[p] + 1;
    fa[u][1] = p;
    for (int k = 2; k <= lg; k++) {
        fa[u][k] = fa[fa[u][k - 1]][k - 1];
    }
    for (int v : g[u]) {
        if (v != p) {
            dfs(v, u);
        }
    }
}

void build(int root = 1) {
    lg = 1;
    while ((1LL << lg) <= n) {
        lg++;
    }
    fa.assign(n + 1, vector<int>(lg + 1));
    dep.assign(n + 1, 0);
    if (n > 0) {
        dfs(root, 0);
    }
}

int kth_up(int u, int k) {
    if (k < 0 || k >= dep[u]) {
        return 0;
    }
    for (int i = 1; i <= lg; i++) {
        if (k >> (i - 1) & 1) {
            u = fa[u][i];
        }
    }
    return u;
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) {
        swap(u, v);
    }
    u = kth_up(u, dep[u] - dep[v]);
    if (u == v) {
        return u;
    }
    for (int k = lg; k >= 1; k--) {
        if (fa[u][k] != fa[v][k]) {
            u = fa[u][k];
            v = fa[v][k];
        }
    }
    return fa[u][1];
}
