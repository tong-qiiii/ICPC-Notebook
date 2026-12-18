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

inline mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

inline ll rnd(ll l, ll r) {
    return uniform_int_distribution<ll>(l, r)(rng);
}
