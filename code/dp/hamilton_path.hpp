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

const ll INF = LLONG_MAX / 4;
int n;
vector<vector<ll>> w, dp;

void extend_path(int u, int mask) {
    for (int v = 1; v <= n; v++) {
        int b = 1 << (v - 1);
        if ((mask & b) || w[u][v] >= INF / 2) {
            continue;
        }
        dp[v][mask | b] = min(dp[v][mask | b], dp[u][mask] + w[u][v]);
    }
}

ll hamilton_path(int s, int t) {
    dp.assign(n + 1, vector<ll>(1 << n, INF));
    if (n == 0) {
        return 0;
    }
    dp[s][1 << (s - 1)] = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        for (int u = 1; u <= n; u++) {
            if (dp[u][mask] != INF) {
                extend_path(u, mask);
            }
        }
    }
    return dp[t][(1 << n) - 1];
}
