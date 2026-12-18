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

ll qpow(ll a, ll b, ll mod) {
    a %= mod;
    if (a < 0) {
        a += mod;
    }

    ll ans = 1 % mod;
    while (b > 0) {
        if (b & 1) {
            ans = (i128)ans * a % mod;
        }
        a = (i128)a * a % mod;
        b >>= 1;
    }
    return ans;
}
