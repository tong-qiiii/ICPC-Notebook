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

struct Poly {
    static constexpr int mod = 998244353;
    vector<int> a;

    static int norm(ll x) {
        x %= mod;
        if (x < 0) {
            x += mod;
        }
        return x;
    }

    Poly(vector<int> v = {0}) : a(std::move(v)) {
        normalize();
    }

    Poly(ll x) : Poly(vector<int>{0, norm(x)}) {}

    int size() const {
        return (int)a.size() - 1;
    }

    int deg() const {
        return size() - 1;
    }

    bool empty() const {
        return size() == 0;
    }

    int operator[](int i) const {
        if (i < 1 || i > size()) {
            return 0;
        }
        return a[i];
    }

    int &raw(int i) {
        return a[i];
    }

    void trim() {
        while (a.size() > 1 && !a.back()) {
            a.pop_back();
        }
    }

    void normalize() {
        if (a.empty()) {
            a.push_back(0);
        }
        a[0] = 0;
        for (int i = 1; i <= size(); i++) {
            a[i] = norm(a[i]);
        }
        trim();
    }

    Poly cut(int n) const {
        vector<int> b = a;
        b.resize(min(size(), max(0, n)) + 1);
        return Poly(std::move(b));
    }

    Poly mul_xk(int k) const {
        assert(k >= 0);
        vector<int> b = a;
        if (!empty()) {
            b.insert(b.begin() + 1, k, 0);
        }
        return Poly(std::move(b));
    }

    Poly div_xk(int k) const {
        assert(k >= 0);
        vector<int> b(1);
        if (k < size()) {
            b.insert(b.end(), a.begin() + k + 1, a.end());
        }
        return Poly(std::move(b));
    }

    Poly rev(int n = -1) const {
        if (n < 0) {
            n = size();
        }
        vector<int> b = a;
        b.resize(n + 1);
        reverse(b.begin() + 1, b.end());
        return Poly(std::move(b));
    }

    bool operator==(const Poly &b) const {
        return a == b.a;
    }

    bool operator!=(const Poly &b) const {
        return !(*this == b);
    }

    Poly operator-() const {
        vector<int> b = a;
        for (int i = 1; i <= size(); i++) {
            b[i] = norm(-(ll)b[i]);
        }
        return Poly(std::move(b));
    }

    Poly operator+(const Poly &b) const {
        vector<int> c(max(size(), b.size()) + 1);
        for (int i = 1; i < (int)c.size(); i++) {
            c[i] = norm((ll)(*this)[i] + b[i]);
        }
        return Poly(std::move(c));
    }

    Poly operator-(const Poly &b) const {
        return *this + (-b);
    }

    Poly operator*(ll k) const {
        vector<int> b = a;
        k = norm(k);
        for (int i = 1; i <= size(); i++) {
            b[i] = (ll)b[i] * k % mod;
        }
        return Poly(std::move(b));
    }

    friend Poly operator*(ll k, const Poly &a) {
        return a * k;
    }

    Poly operator/(ll k) const {
        return *this * invmod(k);
    }

    Poly operator*(const Poly &b) const {
        return Poly(convolution(a, b.a));
    }

    Poly &operator+=(const Poly &b) {
        return *this = *this + b;
    }

    Poly &operator-=(const Poly &b) {
        return *this = *this - b;
    }

    Poly &operator*=(const Poly &b) {
        return *this = *this * b;
    }

    Poly &operator*=(ll k) {
        return *this = *this * k;
    }

    Poly &operator/=(ll k) {
        return *this = *this / k;
    }

    static int power(ll a, ll k) {
        assert(k >= 0);
        ll x = norm(a), r = 1;
        for (; k; k >>= 1, x = x * x % mod) {
            if (k & 1) {
                r = r * x % mod;
            }
        }
        return r;
    }

    static int invmod(ll a) {
        assert(norm(a));
        return power(a, mod - 2);
    }

    struct Fact {
        vector<int> fac, ifac;

        Fact() : fac(2, 1), ifac(2, 1) {}

        void ensure(int n) {
            assert(n >= 0 && n < mod);
            int m = (int)fac.size() - 1;
            if (n + 1 <= m) {
                return;
            }
            fac.resize(n + 2);
            ifac.resize(n + 2);
            for (int i = m; i <= n; i++) {
                fac[i + 1] = (ll)fac[i] * i % mod;
            }
            ifac[n + 1] = invmod(fac[n + 1]);
            for (int i = n; i >= m; i--) {
                ifac[i] = (ll)ifac[i + 1] * i % mod;
            }
        }
    };

    static vector<int> batch(vector<int> a) {
        int n = max(0, (int)a.size() - 1);
        vector<int> p(n + 1, 1), b(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = norm(a[i]);
            p[i] = p[i - 1];
            if (a[i]) {
                p[i] = (ll)p[i] * a[i] % mod;
            }
        }
        int x = invmod(p[n]);
        for (int i = n; i >= 1; i--) {
            if (a[i]) {
                b[i] = (ll)x * p[i - 1] % mod;
                x = (ll)x * a[i] % mod;
            }
        }
        return b;
    }

    static optional<int> sqrtmod(ll a) {
        int x = norm(a);
        if (!x) {
            return 0;
        }
        if (power(x, (mod - 1) / 2) != 1) {
            return nullopt;
        }
        int r = power(x, 60), t = power(x, 119);
        int c = power(3, 119), m = 23;
        while (t != 1) {
            int i = 0, v = t;
            while (v != 1) {
                v = (ll)v * v % mod;
                i++;
            }
            int b = power(c, 1LL << (m - i - 1));
            r = (ll)r * b % mod;
            c = (ll)b * b % mod;
            t = (ll)t * c % mod;
            m = i;
        }
        return min(r, mod - r);
    }

    static void ntt(vector<int> &a, bool inv = false) {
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
            int z = invmod(n);
            for (int i = 1; i <= n; i++) {
                a[i] = (ll)a[i] * z % mod;
            }
        }
    }

    static vector<int> convolution(vector<int> a, vector<int> b) {
        int n = max(0, (int)a.size() - 1), m = max(0, (int)b.size() - 1);
        if (!n || !m) {
            return {0};
        }
        assert(n + (ll)m - 1 <= (1 << 23));
        int N = 1;
        while (N < n + m - 1) {
            N <<= 1;
        }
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
        a.resize(n + m);
        a[0] = 0;
        return a;
    }
};
