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

struct NTT {
    static constexpr int mod = 998244353;

    int norm(long long x) {
        return (x % mod + mod) % mod;
    }

    int qpow(long long a, long long b) {
        assert(b >= 0);
        long long x = norm(a), ans = 1;
        for (; b; b >>= 1, x = x * x % mod) {
            if (b & 1) {
                ans = ans * x % mod;
            }
        }
        return ans;
    }

    int invmod(long long a) {
        assert(a % mod != 0);
        return qpow(a, mod - 2);
    }

    void ntt(vector<int> &a, bool inv = false) {
        if (a.size() <= 1) {
            return;
        }
        assert(a.size() - 1 <= (1 << 23));
        int n = a.size() - 1;
        assert((n & (n - 1)) == 0);

        for (int i = 1, j = 0; i < n; i++) {
            j ^= n - n / (2 * (i & -i));
            if (i < j) {
                swap(a[i + 1], a[j + 1]);
            }
        }
        for (int k = 1; k < n; k *= 2) {
            int w = qpow(3, (mod - 1) / (2 * k));
            for (int l = 1; l <= n; l += 2 * k) {
                long long z = 1;
                for (int i = l; i < l + k; i++) {
                    long long x = a[i], y = z * a[i + k];
                    a[i] = (x + y) % mod;
                    a[i + k] = (x - y) % mod;
                    z = z * w % mod;
                }
            }
        }

        int scale = 1;
        if (inv) {
            reverse(a.begin() + 2, a.end());
            scale = invmod(n);
        }
        for (int i = 1; i <= n; i++) {
            a[i] = norm(1LL * a[i] * scale);
        }
    }

    vector<int> convolution(vector<int> a, vector<int> b) {
        if (a.size() <= 1 || b.size() <= 1) {
            return {0};
        }
        assert(a.size() + b.size() - 3 <= (1 << 23));
        int m = a.size() + b.size() - 3, n = 1;
        while (n < m) {
            n *= 2;
        }
        a.resize(n + 1);
        b.resize(n + 1);
        ntt(a);
        ntt(b);
        for (int i = 1; i <= n; i++) {
            a[i] = 1LL * a[i] * b[i] % mod;
        }
        ntt(a, true);
        a.resize(m + 1);
        a[0] = 0;
        return a;
    }
};
