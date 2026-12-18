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

struct PST {
    vector<array<int, 3>> t;

    PST() : t(1) {}

    int modify(int u, int l, int r, int x, int d = 1) {
        auto [ls, rs, sum] = t[u];
        if (l < r) {
            int m = l + (r - l) / 2;
            if (x <= m) {
                ls = modify(ls, l, m, x, d);
            } else {
                rs = modify(rs, m + 1, r, x, d);
            }
        }
        t.push_back({ls, rs, sum + d});
        return (int)t.size() - 1;
    }

    int count(int u, int v) const {
        return t[v][2] - t[u][2];
    }

    int query(int u, int v, int l, int r, int L, int R) const {
        if (u == v || r < L || R < l) {
            return 0;
        }
        if (L <= l && r <= R) {
            return count(u, v);
        }

        int m = l + (r - l) / 2;
        return query(t[u][0], t[v][0], l, m, L, R)
             + query(t[u][1], t[v][1], m + 1, r, L, R);
    }

    int kth(int u, int v, int l, int r, int k) const {
        if (l == r) {
            return l;
        }

        int m = l + (r - l) / 2;
        int cnt = count(t[u][0], t[v][0]);
        if (k <= cnt) {
            return kth(t[u][0], t[v][0], l, m, k);
        }
        return kth(t[u][1], t[v][1], m + 1, r, k - cnt);
    }
};
