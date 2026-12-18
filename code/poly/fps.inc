#pragma once
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using i128 = __int128;

    Poly deriv() const {
        vector<int> b(max(1, size()));
        for (int i = 2; i <= size(); i++) {
            b[i - 1] = (ll)a[i] * (i - 1) % mod;
        }
        return Poly(std::move(b));
    }

    Poly integr() const {
        assert(size() < mod);
        vector<int> b(size() + 2), iv(size() + 1, 1);
        for (int i = 2; i <= size(); i++) {
            iv[i] = mod - (ll)(mod / i) * iv[mod % i] % mod;
        }
        for (int i = 1; i <= size(); i++) {
            b[i + 1] = (ll)a[i] * iv[i] % mod;
        }
        return Poly(std::move(b));
    }

    Poly inv(int n) const {
        assert(n >= 0 && n < mod);
        if (!n) {
            return Poly();
        }
        assert((*this)[1]);
        Poly f = cut(n), g(invmod(a[1]));
        for (int m = 1; m < n;) {
            m = min(2 * m, n);
            g = (g * (Poly(2) - f.cut(m) * g)).cut(m);
        }
        return g;
    }

    Poly log(int n) const {
        assert(n >= 0 && n < mod);
        if (!n) {
            return Poly();
        }
        assert((*this)[1] == 1);
        Poly f = cut(n);
        return (f.deriv() * f.inv(n)).cut(n - 1).integr();
    }

    Poly exp(int n) const {
        assert(n >= 0 && n < mod);
        if (!n) {
            return Poly();
        }
        assert(!(*this)[1]);
        Poly f = cut(n), g(1);
        for (int m = 1; m < n;) {
            m = min(2 * m, n);
            g = (g * (Poly(1) + f.cut(m) - g.log(m))).cut(m);
        }
        return g;
    }

    Poly pow(ll k, int n) const {
        assert(n >= 0 && n < mod);
        if (!n) {
            return Poly();
        }
        if (!k) {
            return Poly(1);
        }
        int t = 1;
        while (t <= size() && !a[t]) {
            t++;
        }
        if (k < 0) {
            assert(t == 1 && !empty());
        }
        if (t > size()) {
            return Poly();
        }
        int z = t - 1;
        if (z && k > (n - 1) / z) {
            return Poly();
        }
        int shift = z * k;
        ll e = k % (mod - 1);
        if (e < 0) {
            e += mod - 1;
        }
        Poly f = cut(z + n - shift).div_xk(z) / a[t];
        Poly g = (f.log(n - shift) * norm(k)).exp(n - shift);
        return (g * power(a[t], e)).mul_xk(shift);
    }

    optional<Poly> sqrt(int n) const {
        assert(n >= 0 && n < mod);
        if (!n) {
            return Poly();
        }
        int t = 1;
        while (t <= size() && !a[t]) {
            t++;
        }
        if (t > size() || t > n) {
            return Poly();
        }
        int z = t - 1;
        if (z & 1) {
            return nullopt;
        }
        auto r = sqrtmod(a[t]);
        if (!r) {
            return nullopt;
        }
        Poly f = cut(n).div_xk(z), g(*r);
        for (int m = 1; m < n - z;) {
            m = min(2 * m, n - z);
            g = ((g + (f.cut(m) * g.inv(m)).cut(m)) / 2).cut(m);
        }
        return g.mul_xk(z / 2).cut(n);
    }

    pair<Poly, Poly> sincos(int n) const {
        assert(n >= 0 && n < mod);
        if (!n) {
            return {Poly(), Poly()};
        }
        assert(!(*this)[1]);
        int i = power(3, (mod - 1) / 4);
        Poly g = (cut(n) * i).exp(n), h = g.inv(n);
        return {(g - h) / (2LL * i), (g + h) / 2};
    }

    Poly sin(int n) const {
        return sincos(n).first;
    }

    Poly cos(int n) const {
        return sincos(n).second;
    }

    Poly tan(int n) const {
        auto [s, c] = sincos(n);
        return (s * c.inv(n)).cut(n);
    }

    Poly asin(int n) const {
        assert(n >= 0 && n < mod);
        if (!n) {
            return Poly();
        }
        assert(!(*this)[1]);
        Poly f = cut(n);
        auto g = (Poly(1) - (f * f).cut(n)).sqrt(n);
        return (f.deriv() * g->inv(n)).cut(n - 1).integr();
    }

    Poly atan(int n) const {
        assert(n >= 0 && n < mod);
        if (!n) {
            return Poly();
        }
        assert(!(*this)[1]);
        Poly f = cut(n), g = (Poly(1) + (f * f).cut(n)).inv(n);
        return (f.deriv() * g).cut(n - 1).integr();
    }
