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

i128 f(ll x) {
    return i128(x) * x;
}

bool better(i128 a, i128 b, bool mx) {
    if (mx) {
        return a > b;
    }
    return a < b;
}

ll ts(ll l, ll r, bool mx = false) {
    while (i128(r) - l > 3) {
        ll d = (i128(r) - l) / 3;
        ll m1 = l + d, m2 = r - d;
        if (better(f(m2), f(m1), mx)) {
            l = m1 + 1;
        } else {
            r = m2 - 1;
        }
    }
    ll ans = l;
    for (ll x = l; ; ++x) {
        if (better(f(x), f(ans), mx)) {
            ans = x;
        }
        if (x == r) {
            break;
        }
    }
    return ans;
}
