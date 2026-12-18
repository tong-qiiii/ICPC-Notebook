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

db f(db x) {
    return x * x;
}

bool better(db a, db b, bool mx) {
    if (mx) {
        return a > b;
    }
    return a < b;
}

db ts(db l, db r, bool mx = false, int it = 100) {
    for (int i = 0; i < it; ++i) {
        db d = (r - l) / 3;
        db m1 = l + d, m2 = r - d;
        if (m1 == l || m2 == r) {
            break;
        }
        if (better(f(m2), f(m1), mx)) {
            l = m1;
        } else {
            r = m2;
        }
    }
    return l + (r - l) / 2;
}
