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

struct IntSet {
    using ll = long long;
    using i128 = __int128;

    map<ll, ll> seg;

    IntSet() : seg() {}

    void clear() {
        seg.clear();
    }

    void add(ll l, ll r) {
        if (l > r) {
            return;
        }
        auto it = seg.lower_bound(l - (l != LLONG_MIN));
        while (it != seg.end() && it->second <= (i128)r + 1) {
            l = min(l, it->second);
            r = max(r, it->first);
            it = seg.erase(it);
        }
        seg.emplace(r, l);
    }

    void erase(ll l, ll r) {
        if (l > r) {
            return;
        }
        auto it = seg.lower_bound(l);
        while (it != seg.end() && it->second <= r) {
            auto [b, a] = *it;
            it = seg.erase(it);
            if (a < l) {
                seg.emplace(l - 1, a);
            }
            if (b > r) {
                seg.emplace(b, r + 1);
            }
        }
    }

    bool contains(ll x) const {
        auto it = seg.lower_bound(x);
        return it != seg.end() && it->second <= x;
    }
};
