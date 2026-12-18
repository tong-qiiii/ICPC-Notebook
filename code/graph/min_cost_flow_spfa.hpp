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

struct MCMF {
    struct Edge {
        int to, rev;
        long long cap;
        __int128 cost;
    };

    vector<vector<Edge>> g;
    vector<__int128> dis;
    vector<int> pre, vis;

    MCMF(int n = 0)
        : g(n + 1, vector<Edge>(1)), dis(n + 1), pre(n + 1), vis(n + 1) {}

    int add(int u, int v, long long cap, long long cost) {
        int i = g[u].size(), j = g[v].size() + (u == v);
        g[u].push_back({v, j, cap, cost});
        g[v].push_back({u, i, 0, -(__int128)cost});
        return i;
    }

    bool spfa(int s, int t) {
        fill(dis.begin(), dis.end(), (__int128)1 << 120);
        queue<int> q;
        dis[s] = 0;
        vis[s] = 1;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            vis[u] = 0;
            for (int i = 1; i < (int)g[u].size(); i++) {
                Edge &e = g[u][i];
                if (e.cap > 0 && dis[e.to] > dis[u] + e.cost) {
                    dis[e.to] = dis[u] + e.cost;
                    pre[e.to] = e.rev;
                    if (!vis[e.to]) {
                        vis[e.to] = 1;
                        q.push(e.to);
                    }
                }
            }
        }
        return dis[t] != ((__int128)1 << 120);
    }

    long long aug(int u, int s, long long f) {
        if (u == s) {
            return f;
        }
        Edge &e = g[u][pre[u]];
        f = aug(e.to, s, min(f, g[e.to][e.rev].cap));
        e.cap += f;
        g[e.to][e.rev].cap -= f;
        return f;
    }

    pair<long long, long long> flow(int s, int t, long long lim = LLONG_MAX) {
        long long ans = 0;
        __int128 cost = 0;
        while (s != t && ans < lim && spfa(s, t)) {
            long long f = aug(t, s, lim - ans);
            ans += f;
            cost += (__int128)f * dis[t];
        }
        return {ans, (long long)cost};
    }
};
