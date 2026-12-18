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
vector<int> fa, dep, siz, son, top;

void add(int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
}

void dfs1(int u, int p) {
    fa[u] = p;
    dep[u] = dep[p] + 1;
    siz[u] = 1;
    for (int v : g[u]) {
        if (v == p) {
            continue;
        }
        dfs1(v, u);
        siz[u] += siz[v];
        if (siz[v] > siz[son[u]]) {
            son[u] = v;
        }
    }
}

void dfs2(int u, int t) {
    top[u] = t;
    if (son[u]) {
        dfs2(son[u], t);
    }
    for (int v : g[u]) {
        if (v != fa[u] && v != son[u]) {
            dfs2(v, v);
        }
    }
}

void build(int root = 1) {
    fa.assign(n + 1, 0);
    dep.assign(n + 1, 0);
    siz.assign(n + 1, 0);
    son.assign(n + 1, 0);
    top.assign(n + 1, 0);
    if (n > 0) {
        dfs1(root, 0);
        dfs2(root, root);
    }
}

int lca(int u, int v) {
    while (top[u] != top[v]) {
        if (dep[top[u]] < dep[top[v]]) {
            swap(u, v);
        }
        u = fa[top[u]];
    }
    if (dep[u] < dep[v]) {
        return u;
    }
    return v;
}
