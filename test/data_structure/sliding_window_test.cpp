#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>
using namespace std;
using ll = long long;

#include "code/data_structure/sliding_window.hpp"

void solve() {
    int cases = 0;
    auto check = [&](const vector<ll> &b, int len) {
        a = b;
        n = max(0, (int)b.size() - 1);
        k = len;
        window();
        vector<ll> lo(1), hi(1);
        if (k > 0 && k <= n) {
            for (int i = 1; i <= n - k + 1; i++) {
                lo.push_back(*min_element(b.begin() + i, b.begin() + i + k));
                hi.push_back(*max_element(b.begin() + i, b.begin() + i + k));
            }
        }
        assert(mn == lo);
        assert(mx == hi);
        assert(a == b);
        window();
        assert(mn == lo);
        assert(mx == hi);
        assert(a == b);
        cases++;
    };

    check({}, 1);
    check({0}, 0);
    check({0}, 1);
    check({0, LLONG_MIN, LLONG_MAX, LLONG_MIN, 0, LLONG_MAX}, 3);
    for (int n = 0; n <= 8; n++) {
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
            for (int k = -1; k <= n + 1; k++) {
                check(a, k);
            }
        }
    }

    mt19937_64 gen(85);
    for (int t = 1; t <= 3000; t++) {
        int n = gen() % 100 + 1;
        vector<ll> a(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = (ll)(gen() % 2000000000001ULL) - 1000000000000LL;
        }
        check(a, gen() % n + 1);
    }

    int n = 200000;
    int k = 100001;
    vector<ll> a(n + 1);
    for (int mode = 0; mode < 3; mode++) {
        for (int i = 1; i <= n; i++) {
            a[i] = 7;
            if (mode == 0) {
                a[i] = i;
            }
            if (mode == 1) {
                a[i] = -i;
            }
        }
        ::n = n;
        ::k = k;
        ::a = a;
        window();
        assert(mn.size() == (size_t)(n - k + 2));
        assert(mx.size() == mn.size());
        for (int i = 1; i <= n - k + 1; i++) {
            ll lo = 7, hi = 7;
            if (mode == 0) {
                lo = i;
                hi = i + k - 1;
            }
            if (mode == 1) {
                lo = -(i + k - 1);
                hi = -i;
            }
            assert(mn[i] == lo);
            assert(mx[i] == hi);
        }
    }
    cout << "PASS " << cases << " brute-force cases and 3 large cases\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
