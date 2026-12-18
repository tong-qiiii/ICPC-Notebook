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

struct Basis {
    int cnt;
    vector<ll> b;

    Basis() : cnt(0), b(64) {}

    bool insert(ll x) {
        for (int i = 63; i >= 1; i--) {
            if (!(x >> (i - 1) & 1)) {
                continue;
            }
            if (!b[i]) {
                b[i] = x;
                cnt++;
                return true;
            }
            x ^= b[i];
        }
        return false;
    }

    bool contains(ll x) const {
        return rank(x) != -1;
    }

    ll max_xor(ll x = 0) const {
        for (int i = 63; i >= 1; i--) {
            x = max(x, x ^ b[i]);
        }
        return x;
    }

    ll min_nonzero() const {
        for (int i = 1; i <= 63; i++) {
            if (b[i]) {
                return b[i];
            }
        }
        return 0;
    }

    void merge(const Basis &other) {
        for (int i = 1; i <= 63; i++) {
            insert(other.b[i]);
        }
    }

    void rebuild() {
        for (int i = 1; i <= 63; i++) {
            for (int j = i - 1; j >= 1; j--) {
                b[i] = min(b[i], b[i] ^ b[j]);
            }
        }
    }

    ull distinct() const {
        return 1ULL << cnt;
    }

    ll kth(ull k) const {
        if (k >= distinct()) {
            return -1;
        }
        ll ans = 0;
        for (int i = 1; i <= 63; i++) {
            if (b[i]) {
                if (k & 1) {
                    ans ^= b[i];
                }
                k >>= 1;
            }
        }
        return ans;
    }

    ll rank(ll x) const {
        ll ans = 0;
        for (int i = 63; i >= 1; i--) {
            if (b[i]) {
                ans = ans * 2 + ((x ^ b[i]) < x);
                x = min(x, x ^ b[i]);
            }
        }
        if (x) {
            return -1;
        }
        return ans;
    }
};
