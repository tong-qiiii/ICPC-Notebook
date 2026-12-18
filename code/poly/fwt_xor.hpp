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

struct FWTXor {
    static constexpr int mod = 998244353;

    void fwt(vector<int> &a, bool inv = false) {
        if (a.size() <= 1) {
            return;
        }
        size_t n = a.size() - 1;
        assert((n & (n - 1)) == 0);
        long long scale = 1;
        for (size_t k = 1; k < n; k *= 2) {
            if (inv) {
                scale = scale * ((mod + 1) / 2) % mod;
            }
            for (size_t l = 1; l <= n; l += 2 * k) {
                for (size_t i = l; i < l + k; i++) {
                    long long x = a[i], y = a[i + k];
                    a[i] = (x + y) % mod;
                    a[i + k] = (x - y) % mod;
                }
            }
        }
        for (size_t i = 1; i <= n; i++) {
            a[i] = (a[i] * scale % mod + mod) % mod;
        }
    }

    vector<int> convolution(vector<int> a, vector<int> b) {
        size_t n = 1;
        while (n + 1 < max(a.size(), b.size())) {
            n *= 2;
        }
        a.resize(n + 1);
        b.resize(n + 1);
        fwt(a);
        fwt(b);
        for (size_t i = 1; i <= n; i++) {
            a[i] = 1LL * a[i] * b[i] % mod;
        }
        fwt(a, true);
        a[0] = 0;
        return a;
    }
};
