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

struct Lagrange {
    int n, mod;
    vector<int> x, y, w, pre;

    Lagrange(vector<int> xs, vector<int> ys, int p = 998244353) : n(max(0, (int)xs.size() - 1)), mod(p), x(std::move(xs)), y(std::move(ys)), w(n + 1), pre(n + 2) {
        assert(mod >= 2 && max(0, (int)y.size() - 1) == n);
        x.resize(n + 1);
        y.resize(n + 1);
        x[0] = y[0] = 0;
        for (int i = 1; i <= n; i++) {
            x[i] = norm(x[i]);
            y[i] = norm(y[i]);
        }
        for (int i = 1; i <= n; i++) {
            ll d = 1;
            for (int j = 1; j <= n; j++) {
                if (i != j) {
                    d = d * norm((ll)x[i] - x[j]) % mod;
                }
            }
            assert(d);
            w[i] = power(d, mod - 2);
        }
    }

    int norm(ll a) const {
        a %= mod;
        if (a < 0) {
            a += mod;
        }
        return a;
    }

    int power(ll a, int k) const {
        a = norm(a);
        ll r = 1;
        for (; k; k >>= 1) {
            if (k & 1) {
                r = r * a % mod;
            }
            a = a * a % mod;
        }
        return r;
    }

    int query(ll z) {
        z = norm(z);
        pre[1] = 1;
        for (int i = 1; i <= n; i++) {
            pre[i + 1] = (ll)pre[i] * norm(z - x[i]) % mod;
        }
        ll ans = 0, s = 1;
        for (int i = n; i >= 1; i--) {
            ll v = (ll)y[i] * w[i] % mod;
            ans = (ans + v * pre[i] % mod * s) % mod;
            s = s * norm(z - x[i]) % mod;
        }
        return ans;
    }
};
