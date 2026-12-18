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

int n, k;
vector<ll> a, dp;
vector<int> q;

ll f(int j) {
    return dp[j];
}

void monotone_queue_dp() {
    dp.assign(n + 1, 0);
    q.resize(n + 2);
    int l = 1, r = 1;
    q[1] = 0;
    for (int i = 1; i <= n; i++) {
        while (q[l] < i - k) {
            l++;
        }
        dp[i] = a[i] + f(q[l]);
        while (l <= r && f(q[r]) >= f(i)) {
            r--;
        }
        q[++r] = i;
    }
}
