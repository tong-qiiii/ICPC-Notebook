#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>
using namespace std;
using ll = long long;

#include "code/data_structure/cartesian_tree.hpp"

void solve() {
    int cases = 0;
    auto check = [&](const vector<ll> &b) {
        a = b;
        n = max(0, (int)b.size() - 1);
        vector<int> left(n + 1), right(n + 1);
        auto build = [&](auto &&self, int l, int r) -> int {
            if (l > r) {
                return 0;
            }
            int u = l;
            for (int i = l + 1; i <= r; i++) {
                if (b[i] < b[u]) {
                    u = i;
                }
            }
            left[u] = self(self, l, u - 1);
            right[u] = self(self, u + 1, r);
            return u;
        };
        int root = build(build, 1, n);
        cartesian_tree();
        assert(rt == root);
        assert(ls == left);
        assert(rs == right);
        assert(a == b);
        cartesian_tree();
        assert(rt == root);
        assert(ls == left);
        assert(rs == right);
        assert(a == b);
        cases++;
    };

    check({});
    check({0});
    check({LLONG_MAX, LLONG_MIN, LLONG_MAX, LLONG_MIN, 0, LLONG_MAX});
    check({0, 2, 1, 2, 1, 2});
    check({0, 3, 1, 2});
    for (int len = 0; len <= 9; len++) {
        int total = 1;
        for (int i = 1; i <= len; i++) {
            total *= 3;
        }
        for (int mask = 0; mask < total; mask++) {
            vector<ll> b(len + 1);
            int x = mask;
            for (int i = 1; i <= len; i++) {
                b[i] = x % 3 - 1;
                x /= 3;
            }
            check(b);
        }
    }

    mt19937_64 gen(87);
    for (int t = 1; t <= 5000; t++) {
        int len = gen() % 200 + 1;
        vector<ll> b(len + 1);
        for (int i = 1; i <= len; i++) {
            b[i] = (ll)(gen() % 11) - 5;
            if (t % 2 == 0) {
                b[i] = (ll)(gen() % 2000000000001ULL) - 1000000000000LL;
            }
        }
        check(b);
    }

    n = 200000;
    a.resize(n + 1);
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
        cartesian_tree();
        int root = 1;
        if (mode == 1) {
            root = n;
        }
        assert(rt == root);
        for (int i = 1; i <= n; i++) {
            int left = 0, right = 0;
            if (mode == 1) {
                left = i - 1;
            } else if (i < n) {
                right = i + 1;
            }
            assert(ls[i] == left);
            assert(rs[i] == right);
        }
    }
    check({0, 5});
    check({0});
    cout << "PASS " << cases << " brute-force cases and 3 large cases\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
