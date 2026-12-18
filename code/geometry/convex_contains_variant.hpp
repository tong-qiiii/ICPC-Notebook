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

struct ConvexPolygon {
    using P = pair<long long, long long>;
    vector<P> p;

    __int128 cross(P a, P b, P c) {
        return ((__int128)b.first - a.first) * ((__int128)c.second - a.second)
             - ((__int128)b.second - a.second) * ((__int128)c.first - a.first);
    }

    bool on(P a, P b, P q) {
        return cross(a, b, q) == 0 && min(a, b) <= q && q <= max(a, b);
    }

    ConvexPolygon(vector<P> a) : p(1) {
        a.erase(unique(a.begin() + 1, a.end()), a.end());
        if (a.size() > 2 && a[1] == a.back()) {
            a.pop_back();
        }
        int n = (int)a.size() - 1;
        for (int i = 1; i <= n; i++) {
            if (cross(a[(i + n - 2) % n + 1], a[i], a[i % n + 1]) != 0) {
                p.push_back(a[i]);
            }
        }
        if (p.size() == 1 && n > 0) {
            auto [l, r] = minmax_element(a.begin() + 1, a.end());
            p.push_back(*l);
            if (*l != *r) {
                p.push_back(*r);
            }
        }
    }

    int query(P q) {
        int n = (int)p.size() - 1;
        if (n <= 2) {
            return (n > 0 && on(p[1], p[n], q)) - 1;
        }
        if (on(p[1], p[2], q) || on(p[1], p[n], q)) {
            return 0;
        }
        if (cross(p[1], p[2], q) <= 0 || cross(p[1], p[n], q) >= 0) {
            return -1;
        }
        int l = 2, r = n;
        while (l + 1 < r) {
            int m = l + (r - l) / 2;
            if (cross(p[1], p[m], q) >= 0) {
                l = m;
            } else {
                r = m;
            }
        }
        __int128 c = cross(p[l], p[r], q);
        return (c > 0) - (c < 0);
    }
};
