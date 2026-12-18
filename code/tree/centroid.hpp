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

struct Centroid {
    using ll = long long;
    using Graph = vector<vector<pair<int, ll>>>;
    const Graph &g;
    vector<int> siz;
    vector<__int128> dis;

    Centroid(const Graph &g) : g(g), siz(g.size(), 1), dis(g.size()) {}

    void dfs(int u, int p, int l, __int128 d) {
        dis[l] = d;
        siz[u] = 1;
        for (auto [v, w] : g[u]) {
            if (v != p && siz[v]) {
                dfs(v, u, l + siz[u], d + w);
                siz[u] += siz[v];
            }
        }
    }

    ll calc(int l, int r, ll k) {
        sort(dis.begin() + l, dis.begin() + r + 1);
        ll ans = 0;
        for (; l < r; l++) {
            while (l < r && dis[l] + dis[r] > k) {
                r--;
            }
            ans += r - l;
        }
        return ans;
    }

    ll divide(int u, int p, int n, ll k) {
        for (auto [v, w] : g[u]) {
            if (v != p && siz[v] > n / 2) {
                return divide(v, u, n, k);
            }
        }

        siz[u] = 0;
        dis[1] = 0;
        int r = 1;
        ll ans = 0;
        for (auto [v, w] : g[u]) {
            if (siz[v]) {
                dfs(v, u, r + 1, w);
                ans -= calc(r + 1, r + siz[v], k);
                r += siz[v];
            }
        }
        ans += calc(1, n, k);

        for (auto [v, w] : g[u]) {
            if (siz[v]) {
                ans += divide(v, u, siz[v], k);
            }
        }
        siz[u] = 1;
        return ans;
    }

    ll work(ll k) {
        if (g.size() <= 2) {
            return 0;
        }
        dfs(1, 0, 1, 0);
        return divide(1, 0, siz[1], k);
    }
};
