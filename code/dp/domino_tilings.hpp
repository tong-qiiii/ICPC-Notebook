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

int n, m;
vector<string> g;
vector<ll> dp, ndp;

bool blocked(int i, int j) {
    if (n < m) {
        return g[j][i] == '#';
    }
    return g[i][j] == '#';
}

void calc(int i, int j) {
    int b = 1 << (j - 1);
    fill(ndp.begin(), ndp.end(), 0);
    for (int s = 0; s < (int)dp.size(); s++) {
        if (!dp[s]) {
            continue;
        }
        if (blocked(i, j) || (s & b)) {
            ndp[s & ~b] += dp[s];
            continue;
        }
        if (i < max(n, m) && !blocked(i + 1, j)) {
            ndp[s | b] += dp[s];
        }
        if (j < min(n, m) && !(s & (b << 1)) && !blocked(i, j + 1)) {
            ndp[s | (b << 1)] += dp[s];
        }
    }
    dp.swap(ndp);
}

ll domino_tilings() {
    int h = max(n, m), w = min(n, m);
    dp.assign(1 << w, 0);
    ndp.resize(1 << w);
    dp[0] = 1;
    for (int i = 1; i <= h; i++) {
        for (int j = 1; j <= w; j++) {
            calc(i, j);
        }
    }
    return dp[0];
}
