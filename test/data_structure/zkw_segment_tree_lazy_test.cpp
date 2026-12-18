#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>
using namespace std;
using ll = long long;
using i128 = __int128;

#include "code/data_structure/zkw_segment_tree_lazy.hpp"

void solve() {
    ll states = 0, queries = 0;
    auto check = [&](const Seg &seg, const vector<ll> &a) {
        int n = max(0, (int)a.size() - 1);
        assert(seg.n == n);
        assert(seg.query(1, 0) == 0);
        vector<ll> old_sum = seg.sum, old_tag = seg.tag;
        i128 total = 0;
        for (int i = 1; i <= n; i++) {
            total += a[i];
        }
        assert(seg.sum[1] == total);
        vector<int> len(2 * seg.m, 1);
        for (int p = seg.m - 1; p >= 1; p--) {
            len[p] = len[p * 2] * 2;
            i128 want = (i128)seg.sum[p * 2] + seg.sum[p * 2 + 1] + (i128)seg.tag[p] * len[p];
            assert(seg.sum[p] == want);
        }
        for (int l = 1; l <= n; l++) {
            i128 sum = 0;
            for (int r = l; r <= n; r++) {
                sum += a[r];
                assert(seg.query(l, r) == sum);
                queries++;
            }
        }
        assert(seg.sum == old_sum && seg.tag == old_tag);
        states++;
    };

    Seg seg;
    check(seg, {});
    for (int n = 0; n <= 6; n++) {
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
            assert(a == old);
            Seg other(a);
            check(seg, a);
            for (int l = 1; l <= n; l++) {
                for (int r = l; r <= n; r++) {
                    for (ll v = -1; v <= 1; v++) {
                        seg.add(l, r, v);
                        for (int i = l; i <= r; i++) {
                            a[i] += v;
                        }
                        check(seg, a);
                    }
                }
            }
            check(other, old);
        }
    }

    mt19937_64 gen(95);
    for (int n : vector<int>{1, 2, 3, 5, 6, 7, 8, 9, 29, 30, 31, 32, 33, 126, 127, 128, 129}) {
        vector<ll> a(n + 1);
        seg.build(a);
        for (int step = 1; step <= 1000; step++) {
            int l = gen() % n + 1, r = gen() % n + 1;
            if (l > r) {
                swap(l, r);
            }
            if (step % 7 == 0) {
                l = 1;
                r = n;
            }
            if (step % 11 == 0) {
                r = l;
            }
            ll v = (ll)(gen() % 2000001) - 1000000;
            seg.add(l, r, v);
            for (int i = l; i <= r; i++) {
                a[i] += v;
            }
            if (step % 10 == 0) {
                check(seg, a);
            }
        }
    }

    Seg edge(vector<ll>{0, 0});
    edge.add(1, 1, LLONG_MIN);
    check(edge, {0, LLONG_MIN});
    edge.add(1, 1, LLONG_MAX);
    check(edge, {0, -1});
    edge.add(1, 1, 1);
    check(edge, {0, 0});

    int n = 200000;
    seg.build(vector<ll>(n + 1, 0));
    seg.add(1, n, 7);
    seg.add(1, 1, -3);
    seg.add(n, n, -5);
    seg.add(50000, 150000, -2);
    vector<ll> old_sum = seg.sum, old_tag = seg.tag;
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
        ans -= (ll)max(0, min(r, 150000) - max(l, 50000) + 1) * 2;
        assert(seg.query(l, r) == ans);
        queries++;
    }
    assert(seg.sum == old_sum && seg.tag == old_tag);
    seg.build({0});
    seg.add(1, 0, 9);
    check(seg, {0});
    check(edge, {0, 0});
    cout << "PASS " << states << " states, " << queries << " intervals and 200000-element case\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
