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

struct JumpGraphLinear {
    int n, tot, timer;
    vector<int> fa, dep, up, dfn;
    vector<vector<int>> g;

    JumpGraphLinear(const vector<vector<int>> &tree, int root = 1)
        : n(int(tree.size()) - 1), tot(3 * n), timer(0),
          fa(n + 1), dep(n + 1), up(n + 1), dfn(n + 1), g(tot + 1) {
        assert(1 <= root && root <= n);
        dfs(tree, root, 0);
    }

    void p2p(int u, int v, bool rev = false) {
        if (!u) {
            return;
        }
        if (rev) {
            swap(u, v);
        }
        g[u].push_back(v);
    }

    void dfs(const vector<vector<int>> &tree, int u, int p) {
        dfn[u] = ++timer;
        dep[u] = dep[p] + 1;
        fa[u] = up[u] = p;
        p2p(n + u, u);
        p2p(u, 2 * n + u);

        int a = up[p], b = up[a];
        if (p && dep[p] - dep[a] == dep[a] - dep[b]) {
            up[u] = b;
            for (int v : {p, a}) {
                p2p(n + u, n + v);
                p2p(2 * n + v, 2 * n + u);
            }
        }
        for (int v : tree[u]) {
            if (v != p) {
                dfs(tree, v, u);
            }
        }
    }

    // 默认从 s 连向路径，rev 为 true 时反向。s 为 0 时只求 LCA。
    int link(int s, int u, int v, bool rev = false) {
        if (u == v) {
            p2p(s, u, rev);
            return u;
        }
        if (dfn[u] < dfn[v]) {
            swap(u, v);
        }
        if (dfn[up[u]] >= dfn[v]) {
            p2p(s, u + (1 + rev) * n, rev);
            return link(s, up[u], v, rev);
        }
        p2p(s, u, rev);
        return link(s, fa[u], v, rev);
    }

    int lca(int u, int v) {
        return link(0, u, v);
    }

    int kth(int u, int k) const {
        if (k < 0 || k >= dep[u]) {
            return 0;
        }
        if (!k) {
            return u;
        }
        int d = dep[u] - dep[up[u]];
        if (d <= k) {
            return kth(up[u], k - d);
        }
        return kth(fa[u], k - 1);
    }

    int next_on_path(int u, int v) {
        if (lca(u, v) != u) {
            return fa[u];
        }
        return kth(v, dep[v] - dep[u] - 1);
    }
};
