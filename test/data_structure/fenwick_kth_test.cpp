#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>
using namespace std;
using ll = long long;

#include "code/data_structure/fenwick_kth.hpp"

void solve() {
    ll states = 0, queries = 0;
    auto check = [&](const BITKth &b, const vector<ll> &a) {
        ll s = 0;
        assert(b.sum(0) == 0);
        assert(b.kth(0) == 0);
        assert(b.kth(-1) == 0);
        assert(b.kth(LLONG_MIN) == 0);
        for (int i = 1; i <= b.n; i++) {
            ll old = s;
            s += a[i];
            assert(b.sum(i) == s);
            if (a[i] > 0) {
                assert(b.kth(old + 1) == i);
                assert(b.kth(s) == i);
                queries += 2;
            }
        }
        assert(b.total() == s);
        if (s < LLONG_MAX) {
            assert(b.kth(s + 1) == 0);
        }
        if (s < 100) {
            int pos = 1;
            ll prefix = 0;
            for (ll k = 1; k <= s; k++) {
                while (prefix + a[pos] < k) {
                    prefix += a[pos];
                    pos++;
                }
                assert(b.kth(k) == pos);
                queries++;
            }
        }
        states++;
    };

    BITKth b;
    check(b, {0});
    for (int n = 0; n <= 8; n++) {
        int total = 1;
        for (int i = 1; i <= n; i++) {
            total *= 3;
        }
        for (int mask = 0; mask < total; mask++) {
            b.init(n);
            vector<ll> a(n + 1);
            int x = mask;
            for (int i = 1; i <= n; i++) {
                a[i] = x % 3;
                x /= 3;
                b.add(i, a[i]);
            }
            check(b, a);
        }
    }

    mt19937_64 gen(89);
    for (int n : vector<int>{1, 2, 3, 7, 8, 9, 31, 32, 33, 99, 100}) {
        b.init(n);
        vector<ll> a(n + 1);
        for (int step = 1; step <= 1000; step++) {
            int x = gen() % n + 1;
            ll v = gen() % 4;
            if (gen() % 2 == 0) {
                v = -min(v, a[x]);
            }
            a[x] += v;
            b.add(x, v);
            check(b, a);
        }
    }

    BITKth large(9);
    large.add(2, LLONG_MAX - 5);
    large.add(9, 5);
    vector<ll> a(10);
    a[2] = LLONG_MAX - 5;
    a[9] = 5;
    check(large, a);
    large.add(2, -(LLONG_MAX - 5));
    a[2] = 0;
    check(large, a);
    b.init(0);
    check(b, {0});
    check(large, a);

    int n = 200000;
    b.init(n);
    a.assign(n + 1, 1);
    a[0] = 0;
    for (int i = 1; i <= n; i++) {
        b.add(i, 1);
    }
    check(b, a);
    for (int i = 1; i <= n; i += 2) {
        b.add(i, -1);
        a[i] = 0;
    }
    check(b, a);
    for (int i = 2; i <= n; i += 2) {
        b.add(i, -1);
        a[i] = 0;
    }
    check(b, a);
    b.init(1);
    b.add(1, 3);
    check(b, {0, 3});
    cout << "PASS " << states << " frequency states and " << queries << " kth checks\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
