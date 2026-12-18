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

vector<int> a;
Poly f;
Poly::Fact t;

Poly egf() {
    int n = max(0, (int)a.size() - 1);
    t.ensure(max(0, n - 1));
    f = Poly(a);
    for (int i = 1; i <= f.size(); i++) {
        f.raw(i) = (ll)f[i] * t.ifac[i] % Poly::mod;
    }
    return f;
}
