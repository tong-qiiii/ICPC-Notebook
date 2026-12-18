#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>
using namespace std;
using ll = long long;

#include "code/data_structure/sparse_table.hpp"

void solve() {
    int cases = 0;
    ll queries = 0;
    STMax st;
    assert(st.n == 0);
    auto check = [&](const vector<ll> &a) {
        vector<ll> old = a;
        st.build(a);
        STMax other(a);
        int n = max(0, (int)a.size() - 1);
        assert(st.n == n);
        assert(other.n == n);
        for (int l = 1; l <= n; l++) {
            ll ans = a[l];
            for (int r = l; r <= n; r++) {
                ans = max(ans, a[r]);
                assert(st.query(l, r) == ans);
                assert(other.query(l, r) == ans);
                queries++;
            }
        }
        assert(a == old);
        if (n > 0) {
            ll ans = other.query(1, n);
            st.build({0, 99});
            assert(st.query(1, 1) == 99);
            assert(other.query(1, n) == ans);
        }
        cases++;
    };

    check({});
    check({0});
    check({LLONG_MAX, LLONG_MIN, LLONG_MAX, LLONG_MIN, 0, LLONG_MAX});
    check({0, LLONG_MIN});
    for (int len = 0; len <= 8; len++) {
        int total = 1;
        for (int i = 1; i <= len; i++) {
            total *= 3;
        }
        for (int mask = 0; mask < total; mask++) {
            vector<ll> a(len + 1);
            int x = mask;
            for (int i = 1; i <= len; i++) {
                a[i] = x % 3 - 1;
                x /= 3;
            }
            check(a);
        }
    }

    mt19937_64 gen(88);
    for (int t = 1; t <= 2000; t++) {
        int len = gen() % 120 + 1;
        vector<ll> a(len + 1);
        for (int i = 1; i <= len; i++) {
            a[i] = (ll)(gen() % 2000000000001ULL) - 1000000000000LL;
        }
        check(a);
    }
    for (int k = 1; k <= 10; k++) {
        for (int d = -1; d <= 1; d++) {
            vector<ll> a((1 << k) + d + 1);
            for (int i = 1; i < (int)a.size(); i++) {
                a[i] = -(ll)(gen() % 100 + 1);
            }
            check(a);
        }
    }

    int n = 200000;
    vector<ll> a(n + 1);
    for (int mode = 0; mode < 3; mode++) {
        for (int i = 1; i <= n; i++) {
            a[i] = LLONG_MIN;
            if (mode == 0) {
                a[i] = i;
            }
            if (mode == 1) {
                a[i] = -i;
            }
        }
        st.build(a);
        for (int t = 1; t <= 100000; t++) {
            int l = gen() % n + 1;
            int r = gen() % n + 1;
            if (l > r) {
                swap(l, r);
            }
            ll ans = LLONG_MIN;
            if (mode == 0) {
                ans = r;
            }
            if (mode == 1) {
                ans = -l;
            }
            assert(st.query(l, r) == ans);
        }
    }
    check({0});
    cout << "PASS " << cases << " arrays, " << queries << " brute-force intervals and 3 large cases\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
