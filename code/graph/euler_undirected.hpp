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

struct EulerUndir {
    int n, m;
    vector<vector<pair<int, int>>> g;
    vector<int> it, vis, ans;

    EulerUndir(int n = 0) : n(n), m(0), g(n + 1, vector<pair<int, int>>(1)), it(n + 1, 1), vis(1), ans(1) {}

    void init(int n) {
        this->n = n;
        m = 0;
        g.assign(n + 1, vector<pair<int, int>>(1));
        it.assign(n + 1, 1);
        vis.assign(1, 0);
        ans.assign(1, 0);
    }

    void add(int u, int v) {
        ++m;
        g[u].push_back({v, m});
        g[v].push_back({u, m});
    }

    void dfs(int u) {
        while (it[u] < (int)g[u].size()) {
            auto [v, id] = g[u][it[u]];
            ++it[u];
            if (vis[id]) {
                continue;
            }
            vis[id] = 1;
            dfs(v);
        }
        ans.push_back(u);
    }

    bool work() {
        it.assign(n + 1, 1);
        vis.assign(m + 1, 0);
        ans.assign(1, 0);
        if (n == 0) {
            return false;
        }
        int s = 0, cnt = 0;
        for (int u = 1; u <= n; ++u) {
            int d = (int)g[u].size() - 1;
            if (s == 0 && d > 0) {
                s = u;
            }
            if (d % 2 == 1) {
                s = u;
                ++cnt;
            }
        }
        if (cnt != 0 && cnt != 2) {
            return false;
        }
        if (s == 0) {
            s = 1;
        }
        dfs(s);
        if ((int)ans.size() != m + 2) {
            ans.resize(1);
            return false;
        }
        reverse(ans.begin() + 1, ans.end());
        return true;
    }
};
