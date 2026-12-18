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
vector<ll> w, f0, f1;

void dfs(int u, int p) {
    f0[u] = 0;
    f1[u] = w[u];
    for (int v : g[u]) {
        if (v == p) {
            continue;
        }
        dfs(v, u);
        f0[u] += max(f0[v], f1[v]);
        f1[u] += f0[v];
    }
}

ll tree_independent_set(const vector<vector<int>> &a, const vector<ll> &b, int root = 1) {
    n = max(0, (int)b.size() - 1);
    g = a;
    w = b;
    f0.assign(n + 1, 0);
    f1.assign(n + 1, 0);
    if (n == 0) {
        return 0;
    }
    dfs(root, 0);
    return max(f0[root], f1[root]);
}
