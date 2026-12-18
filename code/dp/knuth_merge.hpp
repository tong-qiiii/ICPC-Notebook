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
vector<ll> a, s;
vector<vector<ll>> dp;
vector<vector<int>> opt;

ll cost(int l, int r) {
    return s[r] - s[l - 1];
}

void calc(int l, int r) {
    int L = opt[l][r - 1], R = min(r - 1, opt[l + 1][r]);
    ll best = LLONG_MAX;
    for (int k = L; k <= R; k++) {
        ll v = dp[l][k] + dp[k + 1][r];
        if (v < best) {
            best = v;
            opt[l][r] = k;
        }
    }
    dp[l][r] = best + cost(l, r);
}

ll knuth_merge() {
    s.assign(n + 1, 0);
    dp.assign(n + 1, vector<ll>(n + 1));
    opt.assign(n + 1, vector<int>(n + 1));
    for (int i = 1; i <= n; i++) {
        s[i] = s[i - 1] + a[i];
        opt[i][i] = i;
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
