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

struct LiChaoMin {
    using ll = long long;
    using i128 = __int128;
    ll L, R;
    vector<array<int, 3>> tr;
    vector<array<ll, 2>> a;

    LiChaoMin(ll l, ll r) : L(l), R(r), tr(2), a(1, {0, LLONG_MAX}) {}

    i128 f(int i, ll x) const {
        return (i128)a[i][0] * x + a[i][1];
    }

    int ins(int u, ll l, ll r, int i) {
        if (!u) {
            tr.push_back({i, 0, 0});
            return tr.size() - 1;
        }
        auto [id, ls, rs] = tr[u];
        ll m = l + ((i128)r - l) / 2;
        if (!id || f(i, m) < f(id, m)) {
            swap(i, id);
        }
        if (i && f(i, l) < f(id, l)) {
            ls = ins(ls, l, m, i);
        } else if (i && f(i, r) < f(id, r)) {
            rs = ins(rs, m + 1, r, i);
        }
        tr[u] = {id, ls, rs};
        return u;
    }

    void add(ll k, ll b) {
        a.push_back({k, b});
        ins(1, L, R, a.size() - 1);
    }

    i128 get(int u, ll l, ll r, ll x) const {
        if (!u) {
            return LLONG_MAX;
        }
        auto [id, ls, rs] = tr[u];
        ll m = l + ((i128)r - l) / 2;
        i128 ans = x <= m ? get(ls, l, m, x) : get(rs, m + 1, r, x);
        return min(ans, f(id, x));
    }

    ll query(ll x) const {
        return get(1, L, R, x);
    }
};
