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

struct LiChao {
    using ll = long long;
    using i128 = __int128;
    ll L, R;
    vector<array<int, 3>> tr;
    vector<array<ll, 4>> a;

    LiChao(ll l, ll r) : L(l), R(r), tr(2), a(1, {0, LLONG_MIN}) {}

    i128 f(int i, ll x) const {
        return (i128)a[i][0] * x + a[i][1];
    }

    int ins(int u, ll l, ll r, int i) {
        if (!u) {
            u = tr.size();
            tr.push_back({});
        }
        auto [id, ls, rs] = tr[u];
        auto [k, b, x, y] = a[i];
        ll m = l + ((i128)r - l) / 2;
        bool left = x <= m, right = y > m;
        if (x <= l && r <= y) {
            if (!id || f(i, m) > f(id, m)) {
                swap(i, id);
            }
            left = i && f(i, l) > f(id, l);
            right = i && f(i, r) > f(id, r);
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

    void add(ll k, ll b, ll x = LLONG_MIN, ll y = LLONG_MAX) {
        if (x <= y && x <= R && L <= y) {
            a.push_back({k, b, x, y});
            ins(1, L, R, a.size() - 1);
        }
    }

    i128 get(int u, ll l, ll r, ll x) const {
        if (!u) {
            return LLONG_MIN;
        }
        auto [id, ls, rs] = tr[u];
        ll m = l + ((i128)r - l) / 2;
        i128 ans = x <= m ? get(ls, l, m, x) : get(rs, m + 1, r, x);
        return max(ans, f(id, x));
    }

    ll query(ll x) const {
        return get(1, L, R, x);
    }
};
