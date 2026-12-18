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

struct DiffCons {
    vector<vector<pair<int, ll>>> g;
    vector<i128> dis;
    vector<int> cnt, vis;

    DiffCons(int n = 0) : g(n + 1), dis(n + 1), cnt(n + 1), vis(n + 1) {}

    void init(int n) {
        g.assign(n + 1, {});
        dis.assign(n + 1, 0);
        cnt.assign(n + 1, 0);
        vis.assign(n + 1, 0);
    }

    void leq(int u, int v, ll w) {
        g[u].push_back({v, w});
    }

    bool work() {
        int n = (int)g.size() - 1;
        dis.assign(n + 1, 0);
        cnt.assign(n + 1, 0);
        vis.assign(n + 1, 0);
        queue<int> q;
        for (int u = 1; u <= n; ++u) {
            q.push(u);
            vis[u] = 1;
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            vis[u] = 0;
            for (auto [v, w] : g[u]) {
                if (dis[v] > dis[u] + w) {
                    dis[v] = dis[u] + w;
                    cnt[v] = cnt[u] + 1;
                    if (cnt[v] >= n) {
                        dis.clear();
                        return false;
                    }
                    if (!vis[v]) {
                        q.push(v);
                        vis[v] = 1;
                    }
                }
            }
        }
        return true;
    }
};
