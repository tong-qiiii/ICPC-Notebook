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

struct Dijkstra {
    static constexpr ll INF = 1LL << 62;
    vector<vector<pair<int, ll>>> g;
    vector<ll> dis;

    Dijkstra(int n = 0) : g(n + 1), dis(n + 1, INF) {}

    void add(int u, int v, ll w) {
        g[u].push_back({v, w});
    }

    void work(int s) {
        dis.assign(g.size(), INF);
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> q;
        dis[s] = 0;
        q.push({0, s});

        while (!q.empty()) {
            auto [d, u] = q.top();
            q.pop();
            if (d != dis[u]) {
                continue;
            }
            for (auto [v, w] : g[u]) {
                if (w >= INF - d) {
                    continue;
                }
                if (d + w < dis[v]) {
                    dis[v] = d + w;
                    q.push({dis[v], v});
                }
            }
        }
    }
};
