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

using db = double;

db k = 2;

bool check(db x) {
    return x * x >= k;
}

db bs(db l, db r, int it = 100) {
    if (check(l)) {
        return l;
    }
    for (int i = 0; i < it; ++i) {
        db m = l + (r - l) / 2;
        if (m == l || m == r) {
            break;
        }
        if (check(m)) {
            r = m;
        } else {
            l = m;
        }
    }
    return r;
}
