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

struct PolyVec {
    int mod;

    PolyVec() : mod(998244353) {}

    int norm(ll x) const {
        x %= mod;
        if (x < 0) {
            x += mod;
        }
        return x;
    }

    int power(ll a, ll k) const {
        ll x = norm(a), r = 1;
        for (; k; k >>= 1, x = x * x % mod) {
            if (k & 1) {
                r = r * x % mod;
            }
        }
        return r;
    }

    void trim(vector<int> &a) const {
        while (a.size() > 1 && a.back() == 0) {
            a.pop_back();
        }
        if (a.empty()) {
            a.push_back(0);
        }
    }

    vector<int> cut(vector<int> a, int n) const {
        a.resize(max(0, n) + 1);
        a[0] = 0;
        return a;
    }

    vector<int> add(vector<int> a, const vector<int> &b) const {
        a.resize(max({a.size(), b.size(), size_t(1)}));
        a[0] = 0;
        for (int i = 1; i < (int)b.size(); i++) {
            a[i] = norm((ll)a[i] + b[i]);
        }
        trim(a);
        return a;
    }

    void ntt(vector<int> &a, bool inv = false) const {
        int n = (int)a.size() - 1;
        assert(n > 0 && !(n & (n - 1)) && n <= (1 << 23));
        for (int i = 1, j = 0; i < n; i++) {
            int k = n >> 1;
            while (j & k) {
                j ^= k;
                k >>= 1;
            }
            j ^= k;
            if (i < j) {
                swap(a[i + 1], a[j + 1]);
            }
        }
        for (int k = 1; k < n; k <<= 1) {
            int w = power(3, (mod - 1) / (2 * k));
            for (int i = 1; i <= n; i += 2 * k) {
                ll z = 1;
                for (int j = 0; j < k; j++, z = z * w % mod) {
                    int x = a[i + j], y = z * a[i + j + k] % mod;
                    a[i + j] = norm((ll)x + y);
                    a[i + j + k] = norm((ll)x - y);
                }
            }
        }
        if (inv) {
            reverse(a.begin() + 2, a.end());
            int z = power(n, mod - 2);
            for (int i = 1; i <= n; i++) {
                a[i] = (ll)a[i] * z % mod;
            }
        }
    }

    vector<int> mul(vector<int> a, vector<int> b) const {
        int n = max(0, (int)a.size() - 1), m = max(0, (int)b.size() - 1);
        if (!n || !m) {
            return {0};
        }
        int s = n + m - 1, N = 1;
        while (N < s) {
            N <<= 1;
        }
        assert(N <= (1 << 23));
        a.resize(N + 1);
        b.resize(N + 1);
        for (int i = 1; i <= N; i++) {
            a[i] = norm(a[i]);
            b[i] = norm(b[i]);
        }
        ntt(a);
        ntt(b);
        for (int i = 1; i <= N; i++) {
            a[i] = (ll)a[i] * b[i] % mod;
        }
        ntt(a, true);
        return cut(a, s);
    }

    vector<int> inv(const vector<int> &a, int n) const {
        if (n <= 0) {
            return {0};
        }
        assert(a.size() > 1 && a[1]);
        vector<int> b{0, power(a[1], mod - 2)};
        while ((int)b.size() <= n) {
            int m = min(n, 2 * ((int)b.size() - 1));
            auto c = cut(mul(cut(a, m), b), m);
            for (int i = 1; i <= m; i++) {
                c[i] = norm(-(ll)c[i]);
            }
            c[1] = norm((ll)c[1] + 2);
            b = cut(mul(b, c), m);
        }
        return b;
    }

    vector<int> rem(vector<int> a, vector<int> b) const {
        trim(a);
        trim(b);
        assert(b.size() > 1);
        if (a.size() < b.size()) {
            return a;
        }
        int n = (int)a.size() - 1, m = (int)b.size() - 1, k = n - m + 1;
        reverse(a.begin() + 1, a.end());
        reverse(b.begin() + 1, b.end());
        auto q = cut(mul(cut(a, k), inv(b, k)), k);
        reverse(q.begin() + 1, q.end());
        reverse(a.begin() + 1, a.end());
        reverse(b.begin() + 1, b.end());
        auto c = mul(q, b);
        for (int i = 1; i < m; i++) {
            a[i] = norm((ll)a[i] - c[i]);
        }
        a = cut(a, m - 1);
        trim(a);
        return a;
    }
};
