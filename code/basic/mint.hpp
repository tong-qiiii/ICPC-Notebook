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

int mod = 998244353;

struct Mint {
    int v;

    Mint(ll x = 0) : v(x % mod) {
        if (v < 0) {
            v += mod;
        }
    }

    Mint &operator+=(Mint b) {
        v = (ll(v) + b.v) % mod;
        return *this;
    }

    Mint &operator-=(Mint b) {
        v = (ll(v) - b.v + mod) % mod;
        return *this;
    }

    Mint &operator*=(Mint b) {
        v = ll(v) * b.v % mod;
        return *this;
    }

    Mint &operator/=(Mint b) {
        return *this *= b.inv();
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

    Mint operator-() const {
        return Mint(-v);
    }

    friend bool operator==(Mint a, Mint b) {
        return a.v == b.v;
    }

    friend bool operator!=(Mint a, Mint b) {
        return !(a == b);
    }

    Mint pow(ll b) const {
        Mint a = *this, ans = 1;
        while (b) {
            if (b & 1) {
                ans *= a;
            }
            a *= a;
            b >>= 1;
        }
        return ans;
    }

    Mint inv() const {
        return pow(mod - 2);
    }
};
