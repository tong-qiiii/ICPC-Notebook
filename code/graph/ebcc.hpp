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

struct EBCC {
    int tot, cnt;
    const vector<vector<pair<int, int>>> &g;
    vector<int> dfn, bel, siz, stk, is_bridge;
    vector<pair<int, int>> bridges;

    EBCC(const vector<vector<pair<int, int>>> &g, int m)
        : tot(0), cnt(0), g(g), dfn(g.size()), bel(g.size()),
          siz(g.size()), is_bridge(m + 1) {
        for (int u = 1; u < (int)g.size(); ++u) {
            if (!dfn[u]) {
                dfs(u, 0, -1);
            }
        }
    }

    int dfs(int u, int p, int pe) {
        int low = dfn[u] = ++tot;
        stk.push_back(u);
        for (auto [v, id] : g[u]) {
            if (id == pe) {
                continue;
            }
            if (dfn[v]) {
                low = min(low, dfn[v]);
            } else {
                low = min(low, dfs(v, u, id));
            }
        }

        if (low == dfn[u]) {
            if (p) {
                is_bridge[pe] = 1;
                bridges.push_back({p, u});
            }
            ++cnt;
            int v;
            do {
                v = stk.back();
                stk.pop_back();
                bel[v] = cnt;
                ++siz[cnt];
            } while (v != u);
        }
        return low;
    }

    vector<vector<int>> bridge_tree() const {
        vector<vector<int>> t(cnt + 1);
        for (auto [u, v] : bridges) {
            t[bel[u]].push_back(bel[v]);
            t[bel[v]].push_back(bel[u]);
        }
        return t;
    }
};
