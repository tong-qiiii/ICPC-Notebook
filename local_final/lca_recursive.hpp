#pragma once
#include <iostream>
#include <utility>
#include <vector>

// 输入 n q root，接着是 n - 1 条无向边和 q 对查询点。点号从 1 开始。
// 递归深度取决于树高，长链且栈空间有限时可换用 lca_fast.hpp。
inline void solve() {
    using namespace std;

    int n, q, root;
    if (!(cin >> n >> q >> root)) {
        return;
    }

    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<int> fa(n + 1), dep(n + 1), dfn(n + 1), up(n + 1);
    int timer = 0;
    auto dfs = [&](auto &&self, int u, int p) -> void {
        fa[u] = up[u] = p;
        dep[u] = dep[p] + 1;
        dfn[u] = ++timer;

        // 从 p 连跳到 a、b。若 a 是中点，u 就直接跳到 b。
        int a = up[p], b = up[a];
        if (2 * dep[a] == dep[p] + dep[b]) {
            up[u] = b;
        }

        for (int v : g[u]) {
            if (v != p) {
                self(self, v, u);
            }
        }
    };
    dfs(dfs, root, 0);

    auto lca = [&](int u, int v) {
        if (dfn[u] > dfn[v]) {
            swap(u, v);
        }

        // 固定 u，从 v 向上找第一个 dfn 不超过 dfn[u] 的祖先。
        while (dfn[v] > dfn[u]) {
            if (dfn[up[v]] > dfn[u]) {
                v = up[v];
            } else {
                v = fa[v];
            }
        }
        return v;
    };

    // 从 u 向上走 k 条边，越过根返回 0。
    auto kth = [&](int u, int k) {
        int d = dep[u] - k;
        if (d <= 0) {
            return 0;
        }

        while (dep[u] > d) {
            if (dep[up[u]] >= d) {
                u = up[u];
            } else {
                u = fa[u];
            }
        }
        return u;
    };

    while (q--) {
        int u, v;
        cin >> u >> v;
        cout << lca(u, v) << '\n';
    }
}
