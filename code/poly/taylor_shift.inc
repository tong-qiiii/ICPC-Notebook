#pragma once
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using i128 = __int128;

    Poly shift(ll c) const {
        c = norm(c);
        int n = size();
        if (n < 2 || !c) {
            return *this;
        }
        Fact t;
        t.ensure(n - 1);
        vector<int> x(n + 1), y(n + 1);
        ll p = 1;
        for (int i = 1; i <= n; i++) {
            x[n - i + 1] = (ll)a[i] * t.fac[i] % mod;
            y[i] = p * t.ifac[i] % mod;
            p = p * c % mod;
        }
        auto z = convolution(x, y);
        for (int i = 1; i <= n; i++) {
            x[i] = (ll)z[n - i + 1] * t.ifac[i] % mod;
        }
        return Poly(std::move(x));
    }
