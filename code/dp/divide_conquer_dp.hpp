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
int n, k;
vector<ll> s, dp, ndp;

ll cost(int l, int r) {
    ll x = s[r] - s[l - 1];
    return x * x;
}

void calc(int l, int r, int L, int R) {
    if (l > r) {
        return;
    }
    int mid = l + (r - l) / 2;
    int p = L;
    for (int j = L; j <= min(R, mid - 1); j++) {
        if (dp[j] == INF) {
            continue;
        }
        ll v = dp[j] + cost(j + 1, mid);
        if (v < ndp[mid]) {
            ndp[mid] = v;
            p = j;
        }
    }
    calc(l, mid - 1, L, p);
    calc(mid + 1, r, p, R);
}

void divide_conquer_dp() {
    dp.assign(n + 1, INF);
    if (k > n) {
        return;
    }
    dp[0] = 0;
    for (int t = 1; t <= k; t++) {
        ndp.assign(n + 1, INF);
        calc(t, n, t - 1, n - 1);
        dp.swap(ndp);
    }
}
