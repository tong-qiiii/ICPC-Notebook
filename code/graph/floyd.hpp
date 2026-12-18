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

struct Floyd {
    static constexpr ll INF = 1LL << 62;
    vector<vector<ll>> dis;

    Floyd(int n = 0) : dis(n + 1, vector<ll>(n + 1, INF)) {
        for (int u = 1; u <= n; ++u) {
            dis[u][u] = 0;
        }
    }

    void add(int u, int v, ll w) {
        dis[u][v] = min(dis[u][v], w);
    }

    void work() {
        int n = (int)dis.size() - 1;
        for (int k = 1; k <= n; ++k) {
            for (int u = 1; u <= n; ++u) {
                if (dis[u][k] == INF) {
                    continue;
                }
                for (int v = 1; v <= n; ++v) {
                    if (dis[k][v] == INF) {
                        continue;
                    }
                    i128 d = (i128)dis[u][k] + dis[k][v];
                    if (d < -INF) {
                        d = -INF;
                    }
                    if (d < dis[u][v]) {
                        dis[u][v] = (ll)d;
                    }
                }
            }
        }
    }
};
