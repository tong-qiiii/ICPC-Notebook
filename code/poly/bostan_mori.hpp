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

Poly P, Q, p, q, t, r, s;
vector<int> a, b;
ll n;
int ans;

int bostan_mori() {
    assert(n >= 0 && Q[1]);
    p = P;
    q = Q;
    for (ll k = n; k && !p.empty(); k >>= 1) {
        t = q;
        for (int i = 2; i <= t.size(); i += 2) {
            t.raw(i) = Poly::norm(-t[i]);
        }
        r = p * t;
        s = q * t;
        a.assign(1, 0);
        b.assign(1, 0);
        for (int i = 1 + (k & 1); i <= r.size(); i += 2) {
            a.push_back(r[i]);
        }
        for (int i = 1; i <= s.size(); i += 2) {
            b.push_back(s[i]);
        }
        p = Poly(std::move(a));
        q = Poly(std::move(b));
    }
    ans = (ll)p[1] * Poly::invmod(q[1]) % Poly::mod;
    return ans;
}
