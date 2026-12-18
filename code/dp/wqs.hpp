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
vector<ll> s;
vector<i128> dp;
vector<int> cnt;

ll cost(int l, int r) {
    ll x = s[r] - s[l - 1];
    return x * x;
}

void check(ll w) {
    dp.assign(n + 1, 0);
    cnt.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            i128 v = dp[j] + cost(j + 1, i) + w;
            int c = cnt[j] + 1;
            if (j == 0 || v < dp[i] || (v == dp[i] && c > cnt[i])) {
                dp[i] = v;
                cnt[i] = c;
            }
        }
    }
}

ll wqs(ll l, ll r) {
    while (l < r) {
        ll mid = l + (i128(r) - l + 1) / 2;
        check(mid);
        if (cnt[n] >= k) {
            l = mid;
        } else {
            r = mid - 1;
        }
    }
    check(l);
    return dp[n] - i128(l) * k;
}
