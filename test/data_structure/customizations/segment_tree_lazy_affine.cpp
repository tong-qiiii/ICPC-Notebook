#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>
using namespace std;
using ll = long long;

#include "variant.hpp"

void solve() {
    using Tag = Seg::Tag;
    ll queries = 0;
    auto check = [&](Seg &seg, const vector<ll> &a) {
        for (int l = 1; l <= seg.n; l++) {
            ll sum = 0;
            for (int r = l; r <= seg.n; r++) {
                sum += a[r];
                auto ans = seg.query(l, r);
                assert(ans.sum == sum);
                assert(ans.len == r - l + 1);
                queries++;
            }
        }
    };

    Seg edge(vector<ll>(9, 0));
    edge.modify(1, 8, Tag(2, 0));
    edge.modify(1, 8, Tag(3));
    vector<ll> a(9, 5);
    a[0] = 0;
    check(edge, a);
    edge.modify(1, 8, Tag(3));
    edge.modify(1, 8, Tag(2, 0));
    a.assign(9, 2);
    a[0] = 0;
    check(edge, a);

    mt19937 gen(9101);
    for (int z = 1; z <= 200; z++) {
        int n = gen() % 30 + 1;
        vector<ll> b(n + 1);
        Seg seg(b);
        for (int step = 1; step <= 100; step++) {
            int l = gen() % n + 1, r = gen() % n + 1;
            if (l > r) {
                swap(l, r);
            }
            ll add = (ll)(gen() % 21) - 10;
            ll mul = (ll)(gen() % 3) - 1;
            seg.modify(l, r, Tag(add, mul));
            for (int i = l; i <= r; i++) {
                b[i] = b[i] * mul + add;
            }
            if (step % 10 == 0) {
                check(seg, b);
            }
        }
    }
    cout << "PASS affine tag order: " << queries << " intervals\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
