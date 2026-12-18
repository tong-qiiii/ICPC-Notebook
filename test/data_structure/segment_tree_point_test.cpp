#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>
using namespace std;
using ll = long long;
using i128 = __int128;

#include "code/data_structure/segment_tree_point.hpp"

void solve() {
    using Info = Seg::Info;
    ll states = 0, queries = 0;
    auto check = [&](const Seg &seg, const vector<ll> &a) {
        int n = max(0, (int)a.size() - 1);
        assert(seg.n == n);
        assert(seg.query(1, 0).sum == 0);
        for (int l = 1; l <= n; l++) {
            i128 sum = 0;
            for (int r = l; r <= n; r++) {
                sum += a[r];
                assert(seg.query(l, r).sum == sum);
                queries++;
            }
        }
        states++;
    };

    Seg seg;
    check(seg, {});
    for (int n = 0; n <= 7; n++) {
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
            vector<ll> old = a;
            seg.build(a);
            Seg other(a);
            check(seg, a);
            for (int i = 1; i <= n; i++) {
                for (ll v = -1; v <= 1; v++) {
                    seg.modify(i, Info(v));
                    a[i] = v;
                    check(seg, a);
                }
            }
            check(other, old);
        }
    }

    mt19937_64 gen(92);
    for (int z = 1; z <= 200; z++) {
        int n = gen() % 80 + 1;
        vector<ll> a(n + 1);
        seg.build(a);
        for (int step = 1; step <= 200; step++) {
            int x = gen() % n + 1;
            ll v = (ll)(gen() % 2000000000001ULL) - 1000000000000LL;
            seg.modify(x, Info(v));
            a[x] = v;
            if (step % 10 == 0) {
                check(seg, a);
            }
        }
    }

    Seg edge(vector<ll>{0, LLONG_MIN});
    check(edge, {0, LLONG_MIN});
    edge.modify(1, Info(LLONG_MAX));
    check(edge, {0, LLONG_MAX});
    edge.modify(1, Info(0));
    check(edge, {0, 0});

    int n = 200000;
    vector<ll> a(n + 1, 1);
    a[0] = 0;
    seg.build(a);
    seg.modify(1, Info(-3));
    seg.modify(n, Info(-5));
    seg.modify(100000, Info(7));
    for (int step = 1; step <= 100000; step++) {
        int l = gen() % n + 1, r = gen() % n + 1;
        if (l > r) {
            swap(l, r);
        }
        ll ans = r - l + 1;
        if (l == 1) {
            ans -= 4;
        }
        if (r == n) {
            ans -= 6;
        }
        if (l <= 100000 && 100000 <= r) {
            ans += 6;
        }
        assert(seg.query(l, r).sum == ans);
        queries++;
    }
    assert(a[1] == 1 && a[n] == 1 && a[100000] == 1);
    seg.build({0});
    check(seg, {0});
    cout << "PASS " << states << " states, " << queries << " intervals and 200000-element case\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
