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

struct Lucas {
    static constexpr int mod = 10007;
    vector<ll> fac, ifac;

    Lucas() : fac(), ifac() {
        init();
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

    void init() {
        fac.assign((size_t)mod + 1, 1);
        ifac.assign((size_t)mod + 1, 1);
        for (int i = 1; i < mod; i++) {
            fac[i + 1] = fac[i] * i % mod;
        }
        ifac[mod] = power(fac[mod], mod - 2);
        for (int i = mod - 1; i >= 1; i--) {
            ifac[i] = ifac[i + 1] * i % mod;
        }
    }

    ll C(ll n, ll k) const {
        if (n < 0 || k < 0 || k > n) {
            return 0;
        }
        if (k == 0) {
            return 1;
        }

        int a = n % mod, b = k % mod;
        if (b > a) {
            return 0;
        }
        return fac[a + 1] * ifac[b + 1] % mod * ifac[a - b + 1] % mod * C(n / mod, k / mod) % mod;
    }
};
