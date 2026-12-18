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

Poly f;
ll q;
int m;
vector<int> x, y, h, ans;

vector<int> chirp_z() {
    int n = f.size(), r = Poly::norm(q);
    x.clear();
    y.clear();
    h.clear();
    ans.assign(max(0, m) + 1, 0);
    if (m <= 0 || !n) {
        return ans;
    }
    if (r == 0 || r == 1) {
        int s = 0;
        for (int i = 1; i <= n; i++) {
            s = Poly::norm((ll)s + f[i]);
        }
        fill(ans.begin() + 1, ans.end(), s);
        if (!r) {
            fill(ans.begin() + 2, ans.end(), f[1]);
        }
        return ans;
    }

    assert(2LL * n + m - 2 <= (1 << 23));
    y.resize(n + m);
    ll a = 1, b = 1;
    for (int i = 1; i < (int)y.size(); i++) {
        y[i] = a;
        a = a * b % Poly::mod;
        b = b * r % Poly::mod;
    }
    h = Poly::batch(y);
    x.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        x[n - i + 1] = (ll)f[i] * h[i] % Poly::mod;
    }
    x = Poly::convolution(x, y);
    for (int i = 1; i <= m; i++) {
        ans[i] = (ll)x[n + i - 1] * h[i] % Poly::mod;
    }
    return ans;
}
