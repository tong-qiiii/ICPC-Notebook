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

struct Mint {
    static constexpr int mod = 998244353;
    int v;

    Mint(ll x = 0) : v(x % mod) {
        if (v < 0) {
            v += mod;
        }
    }

    Mint &operator+=(Mint a) {
        ll x = (ll)v + a.v;
        if (x >= mod) {
            x -= mod;
        }
        v = x;
        return *this;
    }

    Mint &operator-=(Mint a) {
        v -= a.v;
        if (v < 0) {
            v += mod;
        }
        return *this;
    }

    Mint &operator*=(Mint a) {
        v = (ll)v * a.v % mod;
        return *this;
    }

    Mint &operator/=(Mint a) {
        return *this *= a.inv();
    }

    Mint operator-() const {
        return Mint(-v);
    }

    Mint pow(ll k) const {
        Mint a = *this, ans = 1;
        while (k > 0) {
            if (k & 1) {
                ans *= a;
            }
            a *= a;
            k >>= 1;
        }
        return ans;
    }

    Mint inv() const {
        return pow(mod - 2);
    }

    friend Mint operator+(Mint a, Mint b) {
        return a += b;
    }

    friend Mint operator-(Mint a, Mint b) {
        return a -= b;
    }

    friend Mint operator*(Mint a, Mint b) {
        return a *= b;
    }

    friend Mint operator/(Mint a, Mint b) {
        return a /= b;
    }

    friend bool operator==(Mint a, Mint b) {
        return a.v == b.v;
    }

    friend bool operator!=(Mint a, Mint b) {
        return a.v != b.v;
    }
};
