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

struct Interpolation {
    int n;
    vector<int> x, y, w;
    vector<Poly> t;

    Interpolation(vector<int> xs) : n(max(0, (int)xs.size() - 1)), x(std::move(xs)), y(n + 1), w(n + 1), t(4 * n + 1) {
        x.resize(n + 1);
        x[0] = 0;
        for (int i = 1; i <= n; i++) {
            x[i] = Poly::norm(x[i]);
        }
        if (n) {
            build(1, 1, n);
            w = Poly::batch(eval(t[1].deriv()));
            for (int i = 1; i <= n; i++) {
                assert(w[i]);
            }
        }
    }

    Poly rem(const Poly &f, const Poly &g) const {
        assert(!g.empty());
        int k = f.size() - g.size() + 1;
        if (k <= 0) {
            return f;
        }
        Poly q = (f.rev().cut(k) * g.rev().inv(k)).cut(k).rev(k);
        return (f - q * g).cut(g.size() - 1);
    }

    void build(int u, int l, int r) {
        if (l == r) {
            t[u] = Poly(vector<int>{0, Poly::norm(-(ll)x[l]), 1});
            return;
        }
        int m = (l + r) / 2;
        build(u * 2, l, m);
        build(u * 2 + 1, m + 1, r);
        t[u] = t[u * 2] * t[u * 2 + 1];
    }

    void dfs(int u, int l, int r, const Poly &f) {
        if (l == r) {
            y[l] = f[1];
            return;
        }
        int m = (l + r) / 2;
        dfs(u * 2, l, m, rem(f, t[u * 2]));
        dfs(u * 2 + 1, m + 1, r, rem(f, t[u * 2 + 1]));
    }

    vector<int> eval(const Poly &f) {
        if (n) {
            dfs(1, 1, n, rem(f, t[1]));
        }
        return y;
    }

    Poly merge(int u, int l, int r) {
        if (l == r) {
            return Poly(y[l]);
        }
        int m = (l + r) / 2;
        return merge(u * 2, l, m) * t[u * 2 + 1] + merge(u * 2 + 1, m + 1, r) * t[u * 2];
    }

    Poly fit(const vector<int> &ys) {
        assert(max(0, (int)ys.size() - 1) == n);
        if (!n) {
            return Poly();
        }
        for (int i = 1; i <= n; i++) {
            y[i] = (ll)Poly::norm(ys[i]) * w[i] % Poly::mod;
        }
        return merge(1, 1, n);
    }
};
