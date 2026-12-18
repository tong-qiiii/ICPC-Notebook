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

int n, m, mod = 998244353;
vector<vector<ll>> a, b;
vector<ll> ans;
vector<int> pos;

ll power(ll a, ll k) {
    ll ans = 1;
    while (k > 0) {
        if (k & 1) {
            ans = ans * a % mod;
        }
        a = a * a % mod;
        k >>= 1;
    }
    return ans;
}

int gauss() {
    b = a;
    ans.assign(m + 1, 0);
    pos.assign(m + 1, 0);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m + 1; j++) {
            b[i][j] %= mod;
            if (b[i][j] < 0) {
                b[i][j] += mod;
            }
        }
    }

    int r = 0;
    for (int c = 1; c <= m && r < n; c++) {
        int k = r + 1;
        while (k <= n && b[k][c] == 0) {
            k++;
        }
        if (k > n) {
            continue;
        }

        swap(b[++r], b[k]);
        pos[c] = r;
        ll t = power(b[r][c], mod - 2);
        for (int j = c; j <= m + 1; j++) {
            b[r][j] = b[r][j] * t % mod;
        }
        for (int i = 1; i <= n; i++) {
            if (i == r || b[i][c] == 0) {
                continue;
            }
            t = b[i][c];
            for (int j = c; j <= m + 1; j++) {
                b[i][j] -= t * b[r][j] % mod;
                if (b[i][j] < 0) {
                    b[i][j] += mod;
                }
            }
        }
    }

    for (int i = r + 1; i <= n; i++) {
        if (b[i][m + 1] != 0) {
            return -1;
        }
    }
    for (int c = 1; c <= m; c++) {
        if (pos[c] != 0) {
            ans[c] = b[pos[c]][m + 1];
        }
    }
    return r;
}
