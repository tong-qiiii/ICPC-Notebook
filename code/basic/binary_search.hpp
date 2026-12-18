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

int n = 0;
vector<ll> a(1);

int ge(ll x) {
    return lower_bound(a.begin() + 1, a.begin() + n + 1, x) - a.begin();
}

int gt(ll x) {
    return upper_bound(a.begin() + 1, a.begin() + n + 1, x) - a.begin();
}

int lt(ll x) {
    return ge(x) - 1;
}

int le(ll x) {
    return gt(x) - 1;
}
