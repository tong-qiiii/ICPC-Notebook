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

vector<int> y, a, b, h, ans;
ll c;
int m;

vector<int> consecutive_shift() {
    int n = max(0, (int)y.size() - 1), r = Poly::norm(c);
    a.clear();
    b.clear();
    h.clear();
    ans.assign(max(0, m) + 1, 0);
    if (m <= 0 || !n) {
        return ans;
    }
    if (n == 1) {
        fill(ans.begin() + 1, ans.end(), Poly::norm(y[1]));
        return ans;
    }
    assert(2LL * n + m - 2 <= (1 << 23));
    Poly::Fact t;
    t.ensure(n - 1);
    a.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        a[i] = (ll)Poly::norm(y[i]) * t.ifac[i] % Poly::mod * t.ifac[n - i + 1] % Poly::mod;
        if ((n - i) & 1) {
            a[i] = Poly::norm(-a[i]);
        }
    }
    b.resize(n + m);
    for (int i = 1; i < (int)b.size(); i++) {
        b[i] = Poly::norm((ll)r + i - n);
    }
    h = Poly::batch(b);
    a = Poly::convolution(a, h);

    ll p = 1;
    for (int i = 1; i <= n; i++) {
        if (b[i]) {
            p = p * b[i] % Poly::mod;
        }
    }
    for (int i = 1; i <= m; i++) {
        int x = Poly::norm((ll)r + i - 1);
        if (x < n) {
            ans[i] = Poly::norm(y[x + 1]);
        } else {
            ans[i] = p * a[n + i - 1] % Poly::mod;
        }
        if (i < m) {
            if (b[i]) {
                p = p * h[i] % Poly::mod;
            }
            if (b[n + i]) {
                p = p * b[n + i] % Poly::mod;
            }
        }
    }
    return ans;
}
