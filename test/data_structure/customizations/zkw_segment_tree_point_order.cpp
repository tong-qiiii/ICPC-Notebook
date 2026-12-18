#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>
using namespace std;
using ll = long long;

#include "variant.hpp"

void solve() {
    ll queries = 0;
    auto apply = [](ll f, ll x) {
        return ((f / 101) * x + f % 101) % 101;
    };
    auto check = [&](const Seg &seg, const vector<ll> &a) {
        assert(seg.query(1, 0) == Seg::E);
        for (int seed = 0; seed <= 1; seed++) {
            ll full = seed;
            for (int i = 1; i <= seg.n; i++) {
                full = apply(a[i], full);
            }
            assert(apply(seg.tr[1], seed) == full);
            for (int l = 1; l <= seg.n; l++) {
                ll x = seed;
                for (int r = l; r <= seg.n; r++) {
                    x = apply(a[r], x);
                    assert(apply(seg.query(l, r), seed) == x);
                    queries++;
                }
            }
        }
    };
    mt19937 gen(9401);
    Seg empty;
    check(empty, {0});
    for (int z = 1; z <= 200; z++) {
        int n = gen() % 30 + 1;
        vector<ll> a(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = gen() % 10201;
        }
        Seg seg(a);
        check(seg, a);
        for (int step = 1; step <= 100; step++) {
            int p = gen() % n + 1;
            a[p] = gen() % 10201;
            seg.modify(p, a[p]);
            if (step % 10 == 0) {
                check(seg, a);
            }
        }
    }
    cout << "PASS noncommutative merge and nonzero identity: " << queries << " interval checks\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
