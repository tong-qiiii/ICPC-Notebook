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

struct VBCC {
    int n, tot, cnt;
    const vector<vector<int>> &g;
    vector<int> dfn, is_cut, stk;
    vector<vector<int>> bcc;

    VBCC(const vector<vector<int>> &g)
        : n((int)g.size() - 1), tot(0), cnt(0), g(g),
          dfn(g.size()), is_cut(g.size()), bcc(1) {
        for (int u = 1; u <= n; ++u) {
            if (!dfn[u]) {
                dfs(u, 0);
            }
        }
        cnt = (int)bcc.size() - 1;
    }

    int dfs(int u, int p) {
        int low = dfn[u] = ++tot;
        int parts = (p != 0);
        for (int v : g[u]) {
            if (dfn[v]) {
                low = min(low, dfn[v]);
                continue;
            }

            int l = (int)stk.size();
            stk.push_back(v);
            int t = dfs(v, u);
            low = min(low, t);
            if (t >= dfn[u]) {
                ++parts;
                stk.push_back(u);
                bcc.emplace_back(stk.begin() + l, stk.end());
                stk.resize(l);
            }
        }
        if (!parts) {
            bcc.push_back({u});
        }
        is_cut[u] = parts > 1;
        return low;
    }

    vector<vector<int>> block_tree() const {
        vector<vector<int>> t(n + cnt + 1);
        for (int i = 1; i <= cnt; ++i) {
            t[n + i] = bcc[i];
            for (int u : bcc[i]) {
                t[u].push_back(n + i);
            }
        }
        return t;
    }
};
