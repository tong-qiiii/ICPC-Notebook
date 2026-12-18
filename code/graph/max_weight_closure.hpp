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

struct MaxWeightClosure {
    struct Edge {
        int v, rev;
        i128 c;
    };

    int n, s, t;
    i128 ans;
    vector<i128> w;
    vector<pair<int, int>> dep;
    vector<vector<int>> g;
    vector<Edge> e;
    vector<int> dis, it, chosen;

    MaxWeightClosure(int n = 0) : n(n), s(n + 1), t(n + 2), ans(0), w(n + 1), dep(1), g(n + 3, vector<int>(1)), e(1), dis(n + 3, -1), it(n + 3, 1), chosen(1) {}

    void addWeight(int u, ll x) {
        w[u] += x;
    }

    void addDependency(int u, int v) {
        dep.push_back({u, v});
    }

    void edge(int u, int v, i128 c) {
        int id = e.size();
        e.push_back({v, id + 1, c});
        e.push_back({u, id, 0});
        g[u].push_back(id);
        g[v].push_back(id + 1);
    }

    bool bfs() {
        dis.assign(n + 3, -1);
        queue<int> q;
        dis[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int i = 1; i < (int)g[u].size(); ++i) {
                const Edge &a = e[g[u][i]];
                int v = a.v;
                if (a.c > 0 && dis[v] == -1) {
                    dis[v] = dis[u] + 1;
                    q.push(v);
                }
            }
        }
        return dis[t] != -1;
    }

    i128 dfs(int u, i128 f) {
        if (u == t) {
            return f;
        }
        for (int &i = it[u]; i < (int)g[u].size(); ++i) {
            int id = g[u][i];
            int v = e[id].v;
            if (e[id].c > 0 && dis[v] == dis[u] + 1) {
                i128 d = dfs(v, min(f, e[id].c));
                if (d > 0) {
                    e[id].c -= d;
                    e[e[id].rev].c += d;
                    return d;
                }
            }
        }
        return 0;
    }

    i128 work() {
        g.assign(n + 3, vector<int>(1));
        e.assign(1, {});
        chosen.assign(1, 0);
        ans = 0;
        for (int u = 1; u <= n; ++u) {
            if (w[u] > 0) {
                ans += w[u];
            }
        }
        i128 cap = ans + 1;
        for (int u = 1; u <= n; ++u) {
            if (w[u] > 0) {
                edge(s, u, w[u]);
            } else if (w[u] < 0) {
                edge(u, t, -w[u]);
            }
        }
        for (int i = 1; i < (int)dep.size(); ++i) {
            auto [u, v] = dep[i];
            edge(u, v, cap);
        }
        while (bfs()) {
            it.assign(n + 3, 1);
            while (i128 d = dfs(s, cap)) {
                ans -= d;
            }
        }
        for (int u = 1; u <= n; ++u) {
            if (dis[u] != -1) {
                chosen.push_back(u);
            }
        }
        return ans;
    }
};
