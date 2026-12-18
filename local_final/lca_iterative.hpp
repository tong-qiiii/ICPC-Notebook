#pragma once
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

// 与 lca.hpp 二选一。输入 n q root，接着是 n - 1 条无向边和 q 对查询点。
inline void solve() {
    using namespace std;

    int n, q, root;
    if (!(cin >> n >> q >> root)) {
        return;
    }

    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }

    // dfn[x] 是点 x 的先序编号，id[u] 是编号 u 对应的点。
    // dep 和 up 都按先序编号下标访问，up[u] 存父亲和跳点的编号。
    struct Link {
        int fa, jump;
    };
    vector<Link> up(n + 1);
    vector<int> dfn(n + 1), id(n + 1), dep(n + 1);
    vector<pair<int, int>> st{{root, 0}};
    int timer = 0;
    while (!st.empty()) {
        auto [x, p] = st.back();
        st.pop_back();

        int u = ++timer;
        dfn[x] = u;
        id[u] = x;
        dep[u] = dep[p] + 1;

        int a = up[p].jump, b = up[a].jump;
        up[u] = {p, dep[p] - dep[a] == dep[a] - dep[b] ? b : p};

        for (int y : g[x]) {
            if (y != id[p]) {
                st.emplace_back(y, u);
            }
        }
    }

    auto lca = [&](int x, int y) {
        int l = min(dfn[x], dfn[y]);
        int r = max(dfn[x], dfn[y]);
        while (r > l) {
            auto [p, j] = up[r];
            r = j >= l ? j : p;
        }
        return id[r];
    };

    while (q--) {
        int x, y;
        cin >> x >> y;
        cout << lca(x, y) << '\n';
    }
}
