#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>
using namespace std;
using ll = long long;

#include "variant.hpp"

void solve() {
    using Info = Seg::Info;
    ll queries = 0;
    auto check = [&](const Seg &seg, const vector<ll> &a) {
        assert(seg.query(1, 0).s.empty());
        for (int l = 1; l <= seg.n; l++) {
            string s;
            for (int r = l; r <= seg.n; r++) {
                if (a[r] != 0) {
                    s += char('a' + a[r] - 1);
                }
                assert(seg.query(l, r).s == s);
                queries++;
            }
        }
    };

    Info a(1), b(2);
    assert((a + b).s == "ab");
    assert((b + a).s == "ba");
    assert((Info() + a).s == "a");
    assert((a + Info()).s == "a");
    mt19937 gen(9201);
    for (int z = 1; z <= 200; z++) {
        int n = gen() % 30 + 1;
        vector<ll> values(n + 1);
        for (int i = 1; i <= n; i++) {
            values[i] = gen() % 4;
        }
        Seg seg(values);
        check(seg, values);
        for (int step = 1; step <= 100; step++) {
            int x = gen() % n + 1;
            values[x] = gen() % 4;
            seg.modify(x, Info(values[x]));
            if (step % 10 == 0) {
                check(seg, values);
            }
        }
    }
    cout << "PASS noncommutative merge: " << queries << " intervals\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
