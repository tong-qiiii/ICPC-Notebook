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

struct CutBridge {
    int tot;
    const vector<vector<pair<int, int>>> &g;
    vector<int> dfn, is_cut;
    vector<pair<int, int>> bridges;

    CutBridge(const vector<vector<pair<int, int>>> &g)
        : tot(0), g(g), dfn(g.size()), is_cut(g.size()) {
        for (int u = 1; u < (int)g.size(); ++u) {
            if (!dfn[u]) {
                dfs(u, -1);
            }
        }
    }

    int dfs(int u, int pe) {
        int low = dfn[u] = ++tot;
        int parts = (pe != -1);
        for (auto [v, id] : g[u]) {
            if (id == pe) {
                continue;
            }
            if (dfn[v]) {
                low = min(low, dfn[v]);
                continue;
            }

            int t = dfs(v, id);
            low = min(low, t);
            if (t >= dfn[u]) {
                ++parts;
            }
            if (t > dfn[u]) {
                bridges.push_back({u, v});
            }
        }
        is_cut[u] = parts > 1;
        return low;
    }
};
