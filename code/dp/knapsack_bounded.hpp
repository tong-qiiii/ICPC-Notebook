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

struct BoundedItem {
    int w, c;
    ll v;
};

const ll NEG = LLONG_MIN / 4;
int m;
vector<ll> dp;

void add(int w, int c, ll v) {
    c = min(c, m / w);
    for (ll k = 1; c > 0; k *= 2) {
        int t = min(k, (ll)c);
        int wt = w * t;
        ll val = v * t;
        for (int j = m; j >= wt; j--) {
            if (dp[j - wt] != NEG) {
                dp[j] = max(dp[j], dp[j - wt] + val);
            }
        }
        c -= t;
    }
}

vector<ll> knapsack_bounded(int c, const vector<BoundedItem> &a, bool exact = false) {
    m = c;
    dp.assign(m + 1, 0);
    if (exact) {
        fill(dp.begin() + 1, dp.end(), NEG);
    }
    for (int i = 1; i < (int)a.size(); i++) {
        add(a[i].w, a[i].c, a[i].v);
    }
    return dp;
}
