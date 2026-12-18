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

struct Kruskal {
    struct Edge {
        int u, v;
        ll w;
    };

    int n, cnt;
    i128 ans;
    vector<Edge> e;
    vector<int> f, siz;

    Kruskal(int n = 0) : n(n), cnt(0), ans(0), e(1), f(n + 1), siz(n + 1, 1) {
        iota(f.begin(), f.end(), 0);
    }

    void add(int u, int v, ll w) {
        e.push_back({u, v, w});
    }

    int find(int u) {
        if (f[u] == u) {
            return u;
        }
        return f[u] = find(f[u]);
    }

    bool work() {
        f.resize(n + 1);
        iota(f.begin(), f.end(), 0);
        siz.assign(n + 1, 1);
        cnt = 0;
        ans = 0;
        if (n <= 1) {
            return true;
        }

        auto a = e;
        sort(a.begin() + 1, a.end(), [](const Edge &a, const Edge &b) {
            return a.w < b.w;
        });
        for (int i = 1; i < (int)a.size(); ++i) {
            auto [u, v, w] = a[i];
            u = find(u);
            v = find(v);
            if (u == v) {
                continue;
            }
            if (siz[u] < siz[v]) {
                swap(u, v);
            }
            f[v] = u;
            siz[u] += siz[v];
            ans += w;
            ++cnt;
            if (cnt == n - 1) {
                break;
            }
        }
        return cnt == n - 1;
    }
};
