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

struct CDQ {
    struct Node {
        long long x = 0, y = 0, z = 0, w = 0, dp = 0;
        int id = 0, rz = 0;
    };

    int n;
    bool sx, sy, sz;
    long long neg;
    vector<Node> a;
    vector<int> b, touched;
    vector<long long> bit;

    CDQ(bool sx = true, bool sy = true, bool sz = true)
        : n(0), sx(sx), sy(sy), sz(sz), neg(LLONG_MIN),
          a(1), b(1), touched(), bit(1, neg) {}

    void modify(int u, long long v) {
        if (v == neg) {
            return;
        }
        for (; u <= n; u += u & -u) {
            if (bit[u] == neg) {
                touched.push_back(u);
            }
            bit[u] = max(bit[u], v);
        }
    }

    long long query(int u) {
        long long ans = neg;
        for (; u > 0; u -= u & -u) {
            ans = max(ans, bit[u]);
        }
        return ans;
    }

    void clear() {
        for (int u : touched) {
            bit[u] = neg;
        }
        touched.clear();
    }

    void trans(int l, int m, int r) {
        vector<int> p(r - l + 2);
        iota(p.begin() + 1, p.end(), l);
        int M = m - l + 1, j = 1;
        auto cmp = [&](int u, int v) {
            return a[u].y < a[v].y;
        };
        sort(p.begin() + 1, p.begin() + M + 1, cmp);
        sort(p.begin() + M + 1, p.end(), cmp);
        for (int k = M + 1; k < (int)p.size(); k++) {
            int v = p[k];
            while (j <= M && (a[p[j]].y < a[v].y ||
                   (!sy && a[p[j]].y == a[v].y))) {
                modify(a[p[j]].rz, a[p[j]].dp);
                j++;
            }
            long long best = query(a[v].rz - sz);
            if (best != neg) {
                a[v].dp = max(a[v].dp, best + a[v].w);
            }
        }
        clear();
    }

    void cdq(int l, int r) {
        if (l >= r) {
            return;
        }
        int m = (l + r) / 2;
        cdq(l, m);
        trans(b[l - 1] + 1, b[m], b[r]);
        cdq(m + 1, r);
    }

    long long work(vector<Node> v) {
        a = std::move(v);
        n = (int)a.size() - 1;
        b.assign(1, 0);
        bit.assign(n + 1, neg);
        touched.clear();
        vector<long long> c(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i].id = i;
            a[i].dp = a[i].w;
            c[i] = a[i].z;
        }
        sort(a.begin() + 1, a.end(), [&](const Node &u, const Node &v) {
            return tie(u.x, u.y, u.z, u.id) < tie(v.x, v.y, v.z, v.id);
        });
        sort(c.begin() + 1, c.end());
        for (int i = 1; i <= n; i++) {
            a[i].rz = lower_bound(c.begin() + 1, c.end(), a[i].z) - c.begin();
            if (!sx || i == n || a[i].x != a[i + 1].x) {
                b.push_back(i);
            }
        }
        cdq(1, (int)b.size() - 1);
        if (!n) {
            return 0;
        }
        long long ans = neg;
        for (int i = 1; i <= n; i++) {
            ans = max(ans, a[i].dp);
        }
        return ans;
    }
};
