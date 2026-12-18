#pragma once
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using i128 = __int128;

    pair<Poly, Poly> divmod(const Poly &g) const {
        assert(!g.empty());
        if (size() < g.size()) {
            return {Poly(), *this};
        }
        int k = size() - g.size() + 1;
        Poly q = (rev().cut(k) * g.rev().inv(k)).cut(k).rev(k);
        return {q, (*this - q * g).cut(g.size() - 1)};
    }

    Poly operator/(const Poly &g) const {
        return divmod(g).first;
    }

    Poly operator%(const Poly &g) const {
        return divmod(g).second;
    }

    Poly &operator/=(const Poly &g) {
        return *this = *this / g;
    }

    Poly &operator%=(const Poly &g) {
        return *this = *this % g;
    }

    struct Tree {
        int n;
        vector<int> x, y;
        vector<Poly> t;

        Tree(vector<int> xs) : n(max(0, (int)xs.size() - 1)), x(std::move(xs)), y(n + 1), t(4 * n + 4) {
            for (int i = 1; i <= n; i++) {
                x[i] = norm(x[i]);
            }
            if (n) {
                build(1, 1, n);
            }
        }

        void build(int u, int l, int r) {
            if (l == r) {
                t[u] = Poly(vector<int>{0, norm(-(ll)x[l]), 1});
                return;
            }
            int m = l + (r - l) / 2;
            build(u * 2, l, m);
            build(u * 2 + 1, m + 1, r);
            t[u] = t[u * 2] * t[u * 2 + 1];
        }

        void dfs(int u, int l, int r, const Poly &f) {
            if (l == r) {
                y[l] = f[1];
                return;
            }
            int m = l + (r - l) / 2;
            dfs(u * 2, l, m, f % t[u * 2]);
            dfs(u * 2 + 1, m + 1, r, f % t[u * 2 + 1]);
        }

        vector<int> eval(const Poly &f) {
            if (n) {
                dfs(1, 1, n, f % t[1]);
            }
            return y;
        }

        Poly collect(int u, int l, int r) const {
            if (l == r) {
                return Poly(y[l]);
            }
            int m = l + (r - l) / 2;
            return collect(u * 2, l, m) * t[u * 2 + 1]
                 + collect(u * 2 + 1, m + 1, r) * t[u * 2];
        }
    };

    vector<int> eval(vector<int> xs) const {
        Tree t(std::move(xs));
        return t.eval(*this);
    }

    static optional<Poly> interpolate(vector<int> xs, const vector<int> &ys) {
        Tree t(std::move(xs));
        assert(t.n == max(0, (int)ys.size() - 1));
        if (!t.n) {
            return Poly();
        }
        auto d = t.eval(t.t[1].deriv());
        for (int i = 1; i <= t.n; i++) {
            if (!d[i]) {
                return nullopt;
            }
        }
        d = batch(d);
        for (int i = 1; i <= t.n; i++) {
            t.y[i] = (ll)norm(ys[i]) * d[i] % mod;
        }
        return t.collect(1, 1, t.n);
    }
