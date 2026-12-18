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

ull gcd(ull a, ull b) {
    while (b) {
        ull r = a % b;
        a = b;
        b = r;
    }
    return a;
}

ull gcd(ll a, ll b) {
    ull x = a, y = b;
    if (a < 0) {
        x = 0 - x;
    }
    if (b < 0) {
        y = 0 - y;
    }
    return gcd(x, y);
}

ull gcd(int a, int b) {
    return gcd(ll(a), ll(b));
}
