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

ll inv_mod(ll a, ll mod) {
    a %= mod;
    if (a < 0) {
        a += mod;
    }

    auto dfs = [](auto &&self, ll a, ll b, ll &x, ll &y) -> ll {
        if (b == 0) {
            x = 1;
            y = 0;
            return a;
        }

        ll g = self(self, b, a % b, y, x);
        y -= a / b * x;
        return g;
    };

    ll x, y;
    if (dfs(dfs, a, mod, x, y) != 1) {
        return -1;
    }
    x %= mod;
    if (x < 0) {
        x += mod;
    }
    return x;
}
