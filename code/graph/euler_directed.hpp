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

struct EulerDir {
    int n, m;
    vector<vector<int>> g;
    vector<int> deg, it, ans;

    EulerDir(int n = 0) : n(n), m(0), g(n + 1, vector<int>(1)), deg(n + 1), it(n + 1, 1), ans(1) {}

    void init(int n) {
        this->n = n;
        m = 0;
        g.assign(n + 1, vector<int>(1));
        deg.assign(n + 1, 0);
        it.assign(n + 1, 1);
        ans.assign(1, 0);
    }

    void add(int u, int v) {
        g[u].push_back(v);
        ++deg[u];
        --deg[v];
        ++m;
    }

    void dfs(int u) {
        while (it[u] < (int)g[u].size()) {
            int v = g[u][it[u]];
            ++it[u];
            dfs(v);
        }
        ans.push_back(u);
    }

    bool work() {
        it.assign(n + 1, 1);
        ans.assign(1, 0);
        if (n == 0) {
            return false;
        }
        int s = 0, a = 0, b = 0;
        for (int u = 1; u <= n; ++u) {
            if (s == 0 && g[u].size() > 1) {
                s = u;
            }
            if (deg[u] == 1) {
                s = u;
                ++a;
            } else if (deg[u] == -1) {
                ++b;
            } else if (deg[u] != 0) {
                return false;
            }
        }
        if (a != b || a > 1) {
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
