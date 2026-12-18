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

vector<int> seq, coef, cur, pre;

vector<int> bm() {
    int n = max(0, (int)seq.size() - 1);
    int d = 0, m = 1, inv = 1;
    cur = pre = {0, 1};
    for (int i = 1; i <= n; i++, m++) {
        ll v = seq[i];
        for (int j = 1; j <= d; j++) {
            v = (v + (ll)cur[j + 1] * seq[i - j]) % Poly::mod;
        }
        int x = Poly::norm(v);
        if (!x) {
            continue;
        }
        ll k = (ll)x * inv % Poly::mod;
        coef = cur;
        cur.resize(max(cur.size(), pre.size() + m), 0);
        for (int j = 1; j < (int)pre.size(); j++) {
            cur[j + m] = Poly::norm(cur[j + m] - k * pre[j]);
        }
        if (2 * d < i) {
            d = i - d;
            pre = std::move(coef);
            inv = Poly::invmod(x);
            m = 0;
        }
    }
    coef.assign(d + 1, 0);
    for (int i = 1; i <= d; i++) {
        coef[i] = Poly::norm(-(ll)cur[i + 1]);
    }
    return coef;
}
