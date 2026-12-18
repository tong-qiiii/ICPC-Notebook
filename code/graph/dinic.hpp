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

struct Dinic {
    struct Edge {
        int to, rev;
        __int128 cap;
    };

    int n;
    vector<vector<Edge>> g;
    vector<int> dep, cur;

    Dinic(int n = 0)
        : n(n), g(n + 1, vector<Edge>(1)), dep(n + 1), cur(n + 1) {}

    int add_node() {
        g.emplace_back(1);
        return ++n;
    }

    int add(int u, int v, long long c, long long r = 0) {
        int i = g[u].size();
        g[u].push_back({v, 0, c});
        int j = g[v].size();
        g[v].push_back({u, i, r});
        g[u][i].rev = j;
        return i;
    }

    void disable(int u, int i) {
        Edge &e = g[u][i];
        g[e.to][e.rev].cap = 0;
        e.cap = 0;
    }

    bool bfs(int s, int t) {
        dep.assign(n + 1, 0);
        cur.assign(n + 1, 1);
        queue<int> q;
        dep[s] = 1;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int i = 1; i < (int)g[u].size(); i++) {
                Edge &e = g[u][i];
                if (e.cap > 0 && !dep[e.to]) {
                    dep[e.to] = dep[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return dep[t] > 0;
    }

    long long dfs(int u, int t, long long f) {
        if (u == t) {
            return f;
        }
        for (int &i = cur[u]; i < (int)g[u].size(); i++) {
            Edge &e = g[u][i];
            if (e.cap > 0 && dep[e.to] == dep[u] + 1) {
                long long w = dfs(e.to, t, min<__int128>(f, e.cap));
                if (w) {
                    e.cap -= w;
                    g[e.to][e.rev].cap += w;
                    return w;
                }
            }
        }
        dep[u] = 0;
        return 0;
    }

    long long maxflow(int s, int t, long long lim = LLONG_MAX) {
        long long ans = 0;
        if (s == t) {
            return 0;
        }
        while (ans < lim && bfs(s, t)) {
            long long f;
            while (ans < lim && (f = dfs(s, t, lim - ans))) {
                ans += f;
            }
        }
        return ans;
    }

    vector<bool> reachable(int s) {
        bfs(s, s);
        return vector<bool>(dep.begin(), dep.end());
    }
};
