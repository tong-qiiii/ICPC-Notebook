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

struct GomoryHu {
    struct Edge {
        int v, rev;
        i128 c;
    };

    static constexpr i128 INF = (i128)1 << 120;
    int n;
    vector<tuple<int, int, ll>> e;
    vector<vector<Edge>> g;
    vector<vector<pair<int, i128>>> tree;
    vector<int> fa, dis, it;
    vector<i128> cut;

    GomoryHu(int n = 0) : n(n), e(1), g(n + 1), tree(n + 1), fa(n + 1), dis(n + 1, -1), it(n + 1, 1), cut(n + 1) {}

    void init(int n) {
        this->n = n;
        e.assign(1, {});
        g.assign(n + 1, {});
        tree.assign(n + 1, {});
        fa.assign(n + 1, 0);
        dis.assign(n + 1, -1);
        it.assign(n + 1, 1);
        cut.assign(n + 1, 0);
    }

    void add(int u, int v, ll w) {
        if (u != v) {
            e.push_back({u, v, w});
        }
    }

    bool bfs(int s, int t) {
        dis.assign(n + 1, -1);
        queue<int> q;
        dis[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int i = 1; i < (int)g[u].size(); ++i) {
                auto [v, rev, c] = g[u][i];
                if (c > 0 && dis[v] == -1) {
                    dis[v] = dis[u] + 1;
                    q.push(v);
                }
            }
        }
        return dis[t] != -1;
    }

    i128 dfs(int u, int t, i128 f) {
        if (u == t) {
            return f;
        }
        for (int &i = it[u]; i < (int)g[u].size(); ++i) {
            Edge &a = g[u][i];
            int v = a.v;
            if (a.c > 0 && dis[v] == dis[u] + 1) {
                i128 d = dfs(v, t, min(f, a.c));
                if (d > 0) {
                    a.c -= d;
                    g[v][a.rev].c += d;
                    return d;
                }
            }
        }
        return 0;
    }

    i128 flow(int s, int t) {
        g.assign(n + 1, vector<Edge>(1));
        for (int i = 1; i < (int)e.size(); ++i) {
            auto [u, v, w] = e[i];
            int a = (int)g[u].size();
            int b = (int)g[v].size();
            g[u].push_back({v, b, w});
            g[v].push_back({u, a, w});
        }
        i128 ans = 0;
        while (bfs(s, t)) {
            it.assign(n + 1, 1);
            while (i128 f = dfs(s, t, INF)) {
                ans += f;
            }
        }
        return ans;
    }

    void build() {
        fa.assign(n + 1, 1);
        fa[0] = 0;
        if (n > 0) {
            fa[1] = 0;
        }
        cut.assign(n + 1, 0);
        tree.assign(n + 1, {});
        for (int u = 2; u <= n; ++u) {
            int t = fa[u];
            cut[u] = flow(u, t);
            for (int v = 1; v <= n; ++v) {
                if (v != u && fa[v] == t && dis[v] != -1) {
                    fa[v] = u;
                }
            }
            if (dis[fa[t]] != -1) {
                fa[u] = fa[t];
                fa[t] = u;
                swap(cut[u], cut[t]);
            }
        }
        for (int u = 2; u <= n; ++u) {
            tree[u].push_back({fa[u], cut[u]});
            tree[fa[u]].push_back({u, cut[u]});
        }
    }

    i128 ask(int u, int p, int t, i128 w) {
        if (u == t) {
            return w;
        }
        for (auto [v, c] : tree[u]) {
            if (v != p) {
                i128 d = ask(v, u, t, min(w, c));
                if (d != -1) {
                    return d;
                }
            }
        }
        return -1;
    }

    i128 query(int u, int v) {
        return ask(u, 0, v, INF);
    }
};
