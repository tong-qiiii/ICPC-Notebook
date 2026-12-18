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

void add(const vector<pair<int, ll>> &a) {
    if (a.size() <= 1) {
        return;
    }
    for (int j = m; j >= 1; j--) {
        for (int i = 1; i < (int)a.size(); i++) {
            auto [w, v] = a[i];
            if (w <= j && dp[j - w] != NEG) {
                dp[j] = max(dp[j], dp[j - w] + v);
            }
        }
    }
}

vector<ll> knapsack_group(int c, const vector<vector<pair<int, ll>>> &g, bool exact = false) {
    m = c;
    dp.assign(m + 1, 0);
    if (exact) {
        fill(dp.begin() + 1, dp.end(), NEG);
    }
    for (int i = 1; i < (int)g.size(); i++) {
        add(g[i]);
    }
    return dp;
}
