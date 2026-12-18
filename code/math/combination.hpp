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

struct Comb {
    static constexpr int mod = 998244353;
    int n;
    vector<ll> fac, ifac;

    Comb(int n = 0) : n(0), fac(), ifac() {
        init(n);
    }

    ll power(ll a, ll b) const {
        ll ans = 1;
        while (b > 0) {
            if (b & 1) {
                ans = ans * a % mod;
            }
            a = a * a % mod;
            b >>= 1;
        }
        return ans;
    }

    void init(int n) {
        if (n < 0 || n >= mod) {
            throw invalid_argument("Comb::init");
        }
        this->n = n;
        fac.assign((size_t)n + 2, 1);
        ifac.assign((size_t)n + 2, 1);
        for (int i = 1; i <= n; i++) {
            fac[i + 1] = fac[i] * i % mod;
        }
        ifac[n + 1] = power(fac[n + 1], mod - 2);
        for (int i = n; i >= 1; i--) {
            ifac[i] = ifac[i + 1] * i % mod;
        }
    }

    ll C(int n, int k) const {
        if (n < 0 || k < 0 || k > n) {
            return 0;
        }
        if (n > this->n) {
            throw out_of_range("Comb::C");
        }
        return fac[n + 1] * ifac[k + 1] % mod * ifac[n - k + 1] % mod;
    }

    ll A(int n, int k) const {
        if (n < 0 || k < 0 || k > n) {
            return 0;
        }
        if (n > this->n) {
            throw out_of_range("Comb::A");
        }
        return fac[n + 1] * ifac[n - k + 1] % mod;
    }
};
