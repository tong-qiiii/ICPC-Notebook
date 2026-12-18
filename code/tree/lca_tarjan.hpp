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

int n, m;
vector<vector<int>> g;
vector<vector<pair<int, int>>> q;
vector<int> fa, siz, anc, vis, ans;

void add(int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
}

int ask(int u, int v) {
    int id = ++m;
    q[u].push_back({v, id});
    q[v].push_back({u, id});
    ans.resize(m + 1);
    ans[id] = 0;
    return id;
}

int find(int u) {
    if (fa[u] == u) {
        return u;
    }
    return fa[u] = find(fa[u]);
}

void merge(int u, int v) {
    u = find(u);
    v = find(v);
    if (u == v) {
        return;
    }
    if (siz[u] < siz[v]) {
        swap(u, v);
    }
    fa[v] = u;
    siz[u] += siz[v];
}

void dfs(int u, int p) {
    anc[u] = u;
    for (int v : g[u]) {
        if (v == p) {
            continue;
        }
        dfs(v, u);
        merge(u, v);
        anc[find(u)] = u;
    }
    vis[u] = 1;
    for (auto [v, id] : q[u]) {
        if (vis[v]) {
            ans[id] = anc[find(v)];
        }
    }
}

void work(int root = 1) {
    fa.resize(n + 1);
    iota(fa.begin(), fa.end(), 0);
    siz.assign(n + 1, 1);
    anc.assign(n + 1, 0);
    vis.assign(n + 1, 0);
    ans.assign(m + 1, 0);
    if (n > 0) {
        dfs(root, 0);
    }
}
