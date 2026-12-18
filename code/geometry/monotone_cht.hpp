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

struct CHT {
    int h;
    vector<pair<ll, ll>> q;

    CHT() : h(1), q(1) {}

    bool empty() const {
        return h == (int)q.size();
    }

    void clear() {
        h = 1;
        q.resize(1);
    }

    i128 f(int i, ll x) const {
        auto [k, b] = q[i];
        return (i128)k * x + b;
    }

    bool bad(int i, int j, ll k, ll b) const {
        auto [x, y] = q[i];
        auto [u, v] = q[j];
        return ((i128)y - v) * ((i128)k - u) >= ((i128)v - b) * ((i128)u - x);
    }

    void add(ll k, ll b) {
        if (!empty() && q.back().first == k) {
            if (q.back().second >= b) {
                return;
            }
            q.pop_back();
        }
        while ((int)q.size() - h >= 2 && bad(q.size() - 2, q.size() - 1, k, b)) {
            q.pop_back();
        }
        q.push_back({k, b});
    }

    i128 query(ll x) {
        assert(!empty());
        while (h + 1 < (int)q.size() && f(h + 1, x) >= f(h, x)) {
            h++;
        }
        return f(h, x);
    }
};
