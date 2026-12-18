#pragma once
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using i128 = __int128;

    Poly compose(const Poly &g, int n) const {
        assert(n >= 0 && n < mod && !g[1]);
        Poly h, t = g.cut(n);
        for (int i = min(size(), n); i >= 1; i--) {
            h = (h * t).cut(n) + Poly(a[i]);
        }
        return h;
    }

    Poly revert(int n) const {
        assert(n >= 0 && n < mod);
        if (!n) {
            return Poly();
        }
        assert(!(*this)[1] && (*this)[2]);
        Poly f = cut(n), g(vector<int>{0, 0, invmod((*this)[2])});
        Poly x(vector<int>{0, 0, 1});
        for (int m = 2; m < n;) {
            m = min(2 * m, n);
            Poly h = f.compose(g, m) - x;
            Poly t = f.deriv().compose(g, m).inv(m);
            g = (g - (h * t).cut(m)).cut(m);
        }
        return g.cut(n);
    }

    int lag(int n, int k = 1) const {
        assert(n >= 0 && n < mod && k >= 0);
        if (!k) {
            if (!n) {
                return 1;
            }
            return 0;
        }
        if (k > n) {
            return 0;
        }
        return (ll)pow(n, n - k + 1)[n - k + 1] * k % mod * invmod(n) % mod;
    }

    int revcoef(int n) const {
        assert(n >= 0 && n < mod);
        if (!n) {
            return 0;
        }
        assert(!(*this)[1] && (*this)[2]);
        return (ll)div_xk(1).pow(-n, n)[n] * invmod(n) % mod;
    }
