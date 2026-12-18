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

vector<int> a, c, x, y;
Poly p, q, t, r, s;
ull k;
int ans;

int linear_nth() {
    assert(k >= 1);
    ans = 0;
    if (k < a.size()) {
        ans = Poly::norm(a[k]);
        return ans;
    }
    int d = max(0, (int)c.size() - 1);
    if (!d) {
        return ans;
    }
    assert((int)a.size() > d);
    x.assign(d + 2, 0);
    x[1] = 1;
    for (int i = 1; i <= d; i++) {
        x[i + 1] = Poly::norm(-(ll)c[i]);
    }
    q = Poly(x);
    p = (Poly(a).cut(d) * q).cut(d);
    for (ull n = k - 1; n && !p.empty(); n >>= 1) {
        t = q;
        for (int i = 2; i <= t.size(); i += 2) {
            t.raw(i) = Poly::norm(-t[i]);
        }
        r = p * t;
        s = q * t;
        x.assign(1, 0);
        y.assign(1, 0);
        for (int i = 1 + (n & 1); i <= r.size(); i += 2) {
            x.push_back(r[i]);
        }
        for (int i = 1; i <= s.size(); i += 2) {
            y.push_back(s[i]);
        }
        p = Poly(std::move(x));
        q = Poly(std::move(y));
    }
    ans = p[1];
    return ans;
}
