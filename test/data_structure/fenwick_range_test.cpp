#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
using namespace std;
using ll = long long;
using i128 = __int128;

#include "code/data_structure/fenwick_range.hpp"

void solve() {
    ll states = 0, queries = 0;
    auto check = [&](const BITRange &b, const vector<ll> &a) {
        vector<i128> s(b.n + 1);
        assert(b.sum(0) == 0);
        for (int i = 1; i <= b.n; i++) {
            s[i] = s[i - 1] + a[i];
            assert(b.sum(i) == s[i]);
            queries++;
        }
        for (int l = 1; l <= b.n; l++) {
            for (int r = l; r <= b.n; r++) {
                assert(b.query(l, r) == s[r] - s[l - 1]);
                queries++;
            }
        }
        states++;
    };

    BITRange b;
    check(b, {0});
    for (int n = 1; n <= 5; n++) {
        int total = 1;
        for (int i = 1; i <= n; i++) {
            total *= 3;
        }
        for (int mask = 0; mask < total; mask++) {
            vector<ll> a(n + 1);
            int x = mask;
            for (int i = 1; i <= n; i++) {
                a[i] = x % 3 - 1;
                x /= 3;
            }
            for (int l = 1; l <= n; l++) {
                for (int r = l; r <= n; r++) {
                    for (ll v = -1; v <= 1; v++) {
                        b.init(n);
                        vector<ll> c = a;
                        for (int i = 1; i <= n; i++) {
                            b.add(i, i, a[i]);
                        }
                        b.add(l, r, v);
                        for (int i = l; i <= r; i++) {
                            c[i] += v;
                        }
                        check(b, c);
                    }
                }
            }
        }
    }

    mt19937_64 gen(90);
    for (int z = 1; z <= 300; z++) {
        int n = gen() % 60 + 1;
        b.init(n);
        vector<ll> a(n + 1);
        for (int step = 1; step <= 100; step++) {
            int l = gen() % n + 1, r = gen() % n + 1;
            if (l > r) {
                swap(l, r);
            }
            ll v = (ll)(gen() % 2000001) - 1000000;
            b.add(l, r, v);
            for (int i = l; i <= r; i++) {
                a[i] += v;
            }
            check(b, a);
        }
    }

    BITRange edge(1);
    edge.add(1, 1, LLONG_MIN);
    check(edge, {0, LLONG_MIN});
    edge.add(1, 1, LLONG_MAX);
    check(edge, {0, -1});
    edge.add(1, 1, 1);
    check(edge, {0, 0});
    edge.init(2);
    ll v = LLONG_MAX / 2;
    edge.add(1, 2, v);
    check(edge, {0, v, v});
    edge.add(2, 2, -v);
    check(edge, {0, v, 0});

    int n = 200000;
    b.init(n);
    b.add(1, n, 7);
    b.add(1, 1, -3);
    b.add(n, n, -5);
    b.add(50000, 150000, -2);
    for (int step = 1; step <= 100000; step++) {
        int l = gen() % n + 1, r = gen() % n + 1;
        if (l > r) {
            swap(l, r);
        }
        ll ans = (ll)(r - l + 1) * 7;
        if (l == 1) {
            ans -= 3;
        }
        if (r == n) {
            ans -= 5;
        }
        int len = max(0, min(r, 150000) - max(l, 50000) + 1);
        ans -= (ll)len * 2;
        assert(b.query(l, r) == ans);
        queries++;
    }
    b.init(0);
    check(b, {0});
    check(edge, {0, v, 0});
    cout << "PASS " << states << " array states, " << queries << " sum checks and 200000-element case\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
