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

int n;
vector<ll> s;
vector<vector<ll>> dp;

ll cost(int l, int r) {
    return s[r] - s[l - 1];
}

void calc(int l, int r) {
    dp[l][r] = LLONG_MAX;
    ll w = cost(l, r);
    for (int k = l; k < r; k++) {
        dp[l][r] = min(dp[l][r], dp[l][k] + dp[k + 1][r] + w);
    }
}

ll interval_merge(const vector<ll> &a) {
    n = max(0, (int)a.size() - 1);
    s.assign(n + 1, 0);
    dp.assign(n + 1, vector<ll>(n + 1, 0));
    for (int i = 1; i <= n; i++) {
        s[i] = s[i - 1] + a[i];
    }
    for (int len = 2; len <= n; len++) {
        for (int l = 1; l + len - 1 <= n; l++) {
            calc(l, l + len - 1);
        }
    }
    if (n == 0) {
        return 0;
    }
    return dp[1][n];
}
