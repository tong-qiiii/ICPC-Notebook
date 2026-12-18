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

struct LowerBoundFlow {
    struct Edge {
        int v, rev;
        i128 c;
    };

    static constexpr i128 INF = (i128)1 << 120;
    int n, s, t;
    bool done, ok;
    vector<vector<int>> g;
    vector<Edge> e;
    vector<pair<int, ll>> pos;
    vector<i128> bal;
    vector<int> dis, it;

    LowerBoundFlow(int n = 0) : n(n), s(n + 1), t(n + 2), done(false), ok(false), g(n + 3, vector<int>(1)), e(1), pos(1), bal(n + 3), dis(n + 3, -1), it(n + 3, 1) {}

    int edge(int u, int v, i128 c) {
        int id = e.size();
        e.push_back({v, id + 1, c});
        e.push_back({u, id, 0});
        g[u].push_back(id);
        g[v].push_back(id + 1);
        return id;
    }

    int add(int u, int v, ll low, ll high) {
        int id = edge(u, v, (i128)high - low);
        pos.push_back({id, low});
        bal[u] -= low;
        bal[v] += low;
        return (int)pos.size() - 1;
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

    bool work() {
        if (done) {
            return ok;
        }
        done = true;
        i128 need = 0;
        for (int u = 1; u <= n; ++u) {
            if (bal[u] > 0) {
                edge(s, u, bal[u]);
                need += bal[u];
            } else if (bal[u] < 0) {
                edge(u, t, -bal[u]);
            }
        }
        i128 f = 0;
        while (bfs()) {
            it.assign(n + 3, 1);
            while (i128 d = dfs(s, INF)) {
                f += d;
            }
        }
        ok = f == need;
        return ok;
    }

    ll edgeFlow(int id) {
        auto [i, low] = pos[id];
        return (ll)(low + e[e[i].rev].c);
    }
};
