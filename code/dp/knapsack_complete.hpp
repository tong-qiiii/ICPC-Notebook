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

const ll NEG = LLONG_MIN / 4;
int m;
vector<ll> dp;

void add(int w, ll v) {
    for (int j = w; j <= m; j++) {
        if (dp[j - w] != NEG) {
            dp[j] = max(dp[j], dp[j - w] + v);
        }
    }
}

vector<ll> knapsack_complete(int c, const vector<pair<int, ll>> &a, bool exact = false) {
    m = c;
    dp.assign(m + 1, 0);
    if (exact) {
        fill(dp.begin() + 1, dp.end(), NEG);
    }
    for (int i = 1; i < (int)a.size(); i++) {
        add(a[i].first, a[i].second);
    }
    return dp;
}
