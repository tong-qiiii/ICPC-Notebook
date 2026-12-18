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

struct Prim {
    int cnt;
    i128 ans;
    vector<vector<pair<int, ll>>> g;
    vector<int> vis;

    Prim(int n = 0) : cnt(0), ans(0), g(n + 1), vis(n + 1) {}

    void add(int u, int v, ll w) {
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }

    bool work(int s = 1) {
        vis.assign(g.size(), 0);
        cnt = 0;
        ans = 0;
        if (g.size() <= 1) {
            return true;
        }
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> q;
        q.push({0, s});
        while (!q.empty()) {
            auto [w, u] = q.top();
            q.pop();
            if (vis[u]) {
                continue;
            }
            vis[u] = 1;
            ++cnt;
            ans += w;
            for (auto [v, w] : g[u]) {
                if (!vis[v]) {
                    q.push({w, v});
                }
            }
        }
        return cnt == (int)g.size() - 1;
    }
};
