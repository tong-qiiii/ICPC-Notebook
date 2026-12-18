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

#include "code/data_structure/segment_tree_lazy.hpp"

void solve() {
    using Tag = Seg::Tag;
    ll states = 0, queries = 0;
    auto check = [&](Seg &seg, const vector<ll> &a) {
        int n = max(0, (int)a.size() - 1);
        assert(seg.n == n);
        assert(seg.query(1, 0).sum == 0);
        assert(seg.query(1, 0).len == 0);
        seg.modify(2, 1, Tag(99));
        for (int l = 1; l <= n; l++) {
            i128 sum = 0;
            for (int r = l; r <= n; r++) {
                sum += a[r];
                auto ans = seg.query(l, r);
                assert(ans.sum == sum);
                assert(ans.len == r - l + 1);
                queries++;
            }
        }
        states++;
    };

    Seg seg;
    check(seg, {});
    seg.modify(1, 0, Tag(1));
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
            check(seg, a);
            for (int l = 1; l <= n; l++) {
                for (int r = l; r <= n; r++) {
                    for (ll v = -1; v <= 1; v++) {
                        seg.modify(l, r, Tag(v));
                        for (int i = l; i <= r; i++) {
                            a[i] += v;
                        }
                        check(seg, a);
                    }
                }
            }
        }
    }

    mt19937_64 gen(91);
    for (int z = 1; z <= 200; z++) {
        int n = gen() % 80 + 1;
        vector<ll> a(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = (ll)(gen() % 201) - 100;
        }
        seg.build(a);
        for (int step = 1; step <= 200; step++) {
            int l = gen() % n + 1, r = gen() % n + 1;
            if (l > r) {
                swap(l, r);
            }
            ll v = (ll)(gen() % 2000001) - 1000000;
            seg.modify(l, r, Tag(v));
            for (int i = l; i <= r; i++) {
                a[i] += v;
            }
            if (step % 10 == 0) {
                check(seg, a);
            }
        }
    }

    Seg edge(vector<ll>{0, 0});
    edge.modify(1, 1, Tag(LLONG_MIN));
    check(edge, {0, LLONG_MIN});
    edge.modify(1, 1, Tag(LLONG_MAX));
    check(edge, {0, -1});
    edge.modify(1, 1, Tag(1));
    check(edge, {0, 0});

    int n = 200000;
    seg.build(vector<ll>(n + 1, 0));
    seg.modify(1, n, Tag(7));
    seg.modify(1, 1, Tag(-3));
    seg.modify(n, n, Tag(-5));
    seg.modify(50000, 150000, Tag(-2));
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
        auto got = seg.query(l, r);
        assert(got.sum == ans);
        assert(got.len == r - l + 1);
        queries++;
    }
    seg.build({0});
    check(seg, {0});
    check(edge, {0, 0});
    cout << "PASS " << states << " states, " << queries << " intervals and 200000-element case\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
