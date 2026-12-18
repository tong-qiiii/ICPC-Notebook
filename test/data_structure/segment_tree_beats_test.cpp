#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <tuple>
#include <vector>
using namespace std;
using ll = long long;
using i128 = __int128;

#include "code/data_structure/segment_tree_beats.hpp"

void solve() {
    using Info = Seg::Info;
    ll states = 0, queries = 0, failures = 0;
    auto key = [](const Info &a) {
        return make_tuple(a.sum, a.mn, a.mx, a.mn2, a.mx2, a.len, a.nmn, a.nmx);
    };
    auto verify = [&](const Info &got, const vector<ll> &a, int l, int r) {
        vector<ll> b(a.begin() + l, a.begin() + r + 1);
        sort(b.begin(), b.end());
        i128 sum = 0;
        for (ll v : b) {
            sum += v;
        }
        assert(got.sum == sum);
        assert(got.len == r - l + 1);
        assert(got.mn == b.front() && got.mx == b.back());
        assert(got.nmn == count(b.begin(), b.end(), b.front()));
        assert(got.nmx == count(b.begin(), b.end(), b.back()));
        b.erase(unique(b.begin(), b.end()), b.end());
        ll mn2 = Info::INF, mx2 = -Info::INF;
        if (b.size() > 1) {
            mn2 = b[1];
            mx2 = b[b.size() - 2];
        }
        assert(got.mn2 == mn2 && got.mx2 == mx2);
        queries++;
    };
    auto check = [&](Seg &seg, const vector<ll> &a) {
        assert(seg.query(1, 0).len == 0);
        seg.add(2, 1, 8);
        seg.chmin(2, 1, -5);
        seg.chmax(2, 1, 5);
        for (int l = 1; l <= seg.n; l++) {
            for (int r = l; r <= seg.n; r++) {
                verify(seg.query(l, r), a, l, r);
            }
        }
        states++;
    };
    auto update = [](Seg &seg, vector<ll> &a, int l, int r, ll v, int op) {
        if (op == 0) {
            seg.add(l, r, v);
        }
        if (op == 1) {
            seg.chmin(l, r, v);
        }
        if (op == 2) {
            seg.chmax(l, r, v);
        }
        for (int i = l; i <= r; i++) {
            if (op == 0) {
                a[i] += v;
            }
            if (op == 1) {
                a[i] = min(a[i], v);
            }
            if (op == 2) {
                a[i] = max(a[i], v);
            }
        }
    };

    Seg seg;
    check(seg, {});
    for (int n = 1; n <= 5; n++) {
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
            seg.build(a);
            Info base = seg.query(1, n);
            for (int op = 0; op < 3; op++) {
                for (ll v = -2; v <= 2; v++) {
                    Info got = base;
                    vector<ll> b = a;
                    bool ok = got.apply(v, op);
                    if (ok) {
                        for (int i = 1; i <= n; i++) {
                            if (op == 0) {
                                b[i] += v;
                            }
                            if (op == 1) {
                                b[i] = min(b[i], v);
                            }
                            if (op == 2) {
                                b[i] = max(b[i], v);
                            }
                        }
                        verify(got, b, 1, n);
                    } else {
                        assert(key(got) == key(base));
                        failures++;
                    }
                }
            }
            for (int l = 1; l <= n; l++) {
                for (int r = l; r <= n; r++) {
                    for (int op = 0; op < 3; op++) {
                        for (ll v = -2; v <= 2; v++) {
                            seg.build(a);
                            vector<ll> b = a;
                            update(seg, b, l, r, v, op);
                            check(seg, b);
                        }
                    }
                }
            }
        }
    }

    mt19937_64 gen(93);
    for (int z = 1; z <= 150; z++) {
        int n = gen() % 35 + 1;
        vector<ll> a(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = (ll)(gen() % 201) - 100;
        }
        seg.build(a);
        for (int step = 1; step <= 300; step++) {
            int l = gen() % n + 1, r = gen() % n + 1;
            if (l > r) {
                swap(l, r);
            }
            if (step % 7 == 0) {
                l = 1;
                r = n;
            }
            int op = gen() % 3;
            ll v = (ll)(gen() % 201) - 100;
            if (op != 0 && step % 5 == 0) {
                vector<ll> b(a.begin() + l, a.begin() + r + 1);
                sort(b.begin(), b.end());
                v = b[b.size() / 2];
            }
            update(seg, a, l, r, v, op);
            if (step % 15 == 0) {
                check(seg, a);
            }
        }
    }

    ll hi = Info::INF - 1, lo = -hi;
    vector<ll> a(9, hi);
    a[0] = 0;
    Seg edge(a);
    update(edge, a, 1, 8, lo, 1);
    check(edge, a);
    update(edge, a, 1, 8, hi, 2);
    check(edge, a);
    update(edge, a, 1, 8, -1, 0);
    check(edge, a);
    Info empty;
    Info old = empty;
    assert(empty.apply(10, 0));
    assert(key(empty) == key(old));

    int n = 200000;
    a.resize(n + 1);
    iota(a.begin() + 1, a.end(), 1);
    seg.build(a);
    seg.add(1, n, 10);
    seg.chmin(1, n, 150010);
    seg.chmax(1, n, 50010);
    seg.add(40000, 160000, -3);
    auto prefix = [](int x) {
        ll ans = (ll)min(x, 50000) * 50000 + (ll)x * 10;
        if (x > 50000) {
            ll r = min(x, 150000);
            ans += (50001 + r) * (r - 50000) / 2;
        }
        if (x > 150000) {
            ans += (ll)(x - 150000) * 150000;
        }
        ans -= (ll)max(0, min(x, 160000) - 40000 + 1) * 3;
        return ans;
    };
    auto value = [](int x) {
        ll v = clamp(x, 50000, 150000) + 10;
        if (40000 <= x && x <= 160000) {
            v -= 3;
        }
        return v;
    };
    for (int step = 1; step <= 100000; step++) {
        int l = gen() % n + 1, r = gen() % n + 1;
        if (l > r) {
            swap(l, r);
        }
        auto got = seg.query(l, r);
        ll mn = min(value(l), value(r)), mx = max(value(l), value(r));
        for (int x : vector<int>{39999, 40000, 50000, 150000, 160000, 160001}) {
            if (l <= x && x <= r) {
                mn = min(mn, value(x));
                mx = max(mx, value(x));
            }
        }
        assert(got.sum == prefix(r) - prefix(l - 1));
        assert(got.mn == mn && got.mx == mx);
        assert(got.len == r - l + 1);
        queries++;
    }
    assert(a[1] == 1 && a[n] == n);
    seg.build({0});
    check(seg, {0});
    check(edge, vector<ll>{0, hi - 1, hi - 1, hi - 1, hi - 1, hi - 1, hi - 1, hi - 1, hi - 1});
    cout << "PASS " << states << " states, " << queries << " queries, " << failures << " unchanged failed applications and 200000-element case\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
