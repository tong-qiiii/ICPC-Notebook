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

struct SCC {
    int tot, cnt;
    const vector<vector<int>> &g;
    vector<int> dfn, bel, siz, stk, ord;

    SCC(const vector<vector<int>> &g)
        : tot(0), cnt(0), g(g), dfn(g.size()), bel(g.size()), siz(g.size()) {
        for (int u = 1; u < (int)g.size(); ++u) {
            if (!dfn[u]) {
                dfs(u);
            }
        }
    }

    int dfs(int u) {
        int low = dfn[u] = ++tot;
        stk.push_back(u);
        for (int v : g[u]) {
            if (!dfn[v]) {
                low = min(low, dfs(v));
            } else if (!bel[v]) {
                low = min(low, dfn[v]);
            }
        }

        if (low == dfn[u]) {
            ++cnt;
            int v;
            do {
                v = stk.back();
                stk.pop_back();
                bel[v] = cnt;
                ++siz[cnt];
                ord.push_back(v);
            } while (v != u);
        }
        return low;
    }

    vector<vector<int>> dag() const {
        vector<vector<int>> d(cnt + 1);
        vector<int> vis(cnt + 1);
        for (int u : ord) {
            int a = bel[u];
            for (int v : g[u]) {
                int b = bel[v];
                if (a != b && vis[b] != a) {
                    vis[b] = a;
                    d[a].push_back(b);
                }
            }
        }
        return d;
    }
};
