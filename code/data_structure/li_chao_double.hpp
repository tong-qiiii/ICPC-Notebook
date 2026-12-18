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

struct LiChaoD {
    using ll = long long;
    using db = double;
    ll L, R;
    vector<array<int, 3>> tr;
    vector<tuple<db, db, ll, ll>> a;

    LiChaoD(ll l, ll r) : L(l), R(r), tr(2), a(1, {0, -INFINITY, 0, 0}) {}

    db f(int i, ll x) const {
        auto [k, b, l, r] = a[i];
        return fma(k, (db)x, b);
    }

    bool better(int i, int j, ll x) const {
        auto [k, b, l, r] = a[i];
        auto [p, q, s, t] = a[j];
        db u = f(i, x), v = f(j, x);
        return u > v || (u == v && fma(k - p, (db)x, b - q) > 0);
    }

    int ins(int u, ll l, ll r, int i) {
        if (!u) {
            u = tr.size();
            tr.push_back({});
        }
        auto [id, ls, rs] = tr[u];
        auto [k, b, x, y] = a[i];
        ll m = l + ((__int128)r - l) / 2;
        bool left = x <= m, right = y > m;
        if (x <= l && r <= y) {
            if (!id || better(i, id, m)) {
                swap(i, id);
            }
            left = i && better(i, id, l);
            right = i && !left && better(i, id, r);
        }
        if (left) {
            ls = ins(ls, l, m, i);
        }
        if (right) {
            rs = ins(rs, m + 1, r, i);
        }
        tr[u] = {id, ls, rs};
        return u;
    }

    void add(db k, db b, ll x = LLONG_MIN, ll y = LLONG_MAX) {
        if (x <= y && x <= R && L <= y) {
            a.push_back({k, b, x, y});
            ins(1, L, R, a.size() - 1);
        }
    }

    db get(int u, ll l, ll r, ll x) const {
        if (!u) {
            return -INFINITY;
        }
        auto [id, ls, rs] = tr[u];
        ll m = l + ((__int128)r - l) / 2;
        db ans = x <= m ? get(ls, l, m, x) : get(rs, m + 1, r, x);
        return max(ans, f(id, x));
    }

    db query(ll x) const {
        return get(1, L, R, x);
    }
};
