#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>
using namespace std;
using ll = long long;

#include "code/data_structure/prefix_linear_basis.hpp"

void solve() {
    ll cases = 0, queries = 0;
    auto check = [&](const vector<int> &a) {
        int n = max(0, (int)a.size() - 1);
        vector<LinearBasis> pre(n + 1);
        for (int i = 1; i <= n; i++) {
            pre[i] = pre[i - 1];
            pre[i].insert(a[i], i);
        }
        assert(pre[0].query(1) == 0);
        for (int l = 1; l <= n; l++) {
            vector<int> values{0};
            for (int r = l; r <= n; r++) {
                int size = values.size();
                for (int i = 0; i < size; i++) {
                    values.push_back(values[i] ^ a[r]);
                }
                assert(pre[r].query(l) == *max_element(values.begin(), values.end()));
                assert(pre[r].query(r + 1) == 0);
                queries++;
            }
        }
        cases++;
    };

    check({});
    check({0});
    check({0, INT_MAX, 1 << 30, 0, INT_MAX, (1 << 30) - 1});
    for (int n = 1; n <= 6; n++) {
        int total = 1;
        for (int i = 1; i <= n; i++) {
            total *= 4;
        }
        for (int mask = 0; mask < total; mask++) {
            vector<int> a(n + 1);
            int x = mask;
            for (int i = 1; i <= n; i++) {
                a[i] = x % 4;
                x /= 4;
            }
            check(a);
        }
    }

    mt19937 gen(97);
    for (int z = 1; z <= 2000; z++) {
        int n = gen() % 12 + 1;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = gen() & INT_MAX;
        }
        check(a);
    }

    LinearBasis b;
    b.insert(1, 1);
    b.insert(1, 2);
    assert(b.query(2) == 1);
    assert(b.query(3) == 0);
    LinearBasis old = b;
    b.insert(2, 3);
    assert(b.query(1) == 3);
    assert(old.query(1) == 1);
    b = LinearBasis();
    b.insert(0, 1);
    assert(b.query(1) == 0);

    int n = 200000;
    vector<LinearBasis> pre(n + 1);
    for (int i = 1; i <= n; i++) {
        pre[i] = pre[i - 1];
        pre[i].insert(1 << ((i - 1) % 31), i);
    }
    for (int step = 1; step <= 100000; step++) {
        int l = gen() % n + 1, r = gen() % n + 1;
        if (l > r) {
            swap(l, r);
        }
        int ans = 0;
        for (int i = l; i <= min(r, l + 30); i++) {
            ans |= 1 << ((i - 1) % 31);
        }
        assert(pre[r].query(l) == ans);
        queries++;
    }
    cout << "PASS " << cases << " arrays, " << queries << " intervals and 200000-prefix case\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
