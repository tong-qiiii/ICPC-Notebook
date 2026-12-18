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

struct MoTree {
    using T = long long;
    vector<T> ans;
    vector<int> fa, dep, up, in, e;

    void dfs(const vector<vector<int>> &g, int u, int p) {
        fa[u] = up[u] = p;
        dep[u] = dep[p] + 1;
        int x = up[p], y = up[x];
        if (dep[p] - dep[x] == dep[x] - dep[y]) {
            up[u] = y;
        }
        in[u] = e.size();
        e.push_back(u);
        for (int v : g[u]) {
            if (v != p) {
                dfs(g, v, u);
            }
        }
        e.push_back(u);
    }

    int lca(int u, int v) {
        while (u != v) {
            if (in[u] < in[v]) {
                swap(u, v);
            }
            if (in[up[u]] >= in[v]) {
                u = up[u];
            } else {
                u = fa[u];
            }
        }
        return u;
    }

    MoTree(const vector<vector<int>> &g, const vector<int> &a,
           const vector<pair<int, int>> &q) : ans(q.size()), fa(g.size()),
           dep(g.size()), up(g.size()), in(g.size()), e(1) {
        if (g.size() > 1) {
            dfs(g, 1, 0);
        }
        int m = (int)q.size() - 1;
        int B = max(1, int((e.size() - 1) / sqrt(max(1, m))));
        vector<array<int, 4>> ord;
        for (int i = 1; i <= m; i++) {
            auto [u, v] = q[i];
            auto [l, r] = minmax({in[u], in[v]});
            int b = (l - 1) / B;
            if (b & 1) {
                r = -r;
            }
            ord.push_back({b, r, l, i});
        }
        sort(ord.begin(), ord.end());

        T now = 0;
        vector<int> vis(g.size());
        auto flip = [&](int u) {
            if (vis[u]) {
                now -= a[u];
            } else {
                now += a[u];
            }
            vis[u] ^= 1;
        };
        auto move = [&](int &p, int x) {
            while (p < x) {
                flip(e[++p]);
            }
            while (p > x) {
                flip(e[p--]);
            }
        };

        int L = 0, R = 0;
        for (auto [b, r, l, i] : ord) {
            move(L, l);
            move(R, abs(r));
            auto [u, v] = q[i];
            int w = lca(u, v);
            flip(w);
            ans[i] = now;
            flip(w);
        }
    }
};
