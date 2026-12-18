#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <utility>
#include <vector>
using namespace std;
using ll = long long;
using i128 = __int128;

#include "code/data_structure/line_hull.hpp"

void solve() {
    ll cases = 0, queries = 0;
    auto brute = [](const vector<pair<ll, ll>> &a, ll x) {
        if (a.empty()) {
            return (i128)LLONG_MIN;
        }
        i128 ans = (i128)a[0].first * x + a[0].second;
        for (auto [k, b] : a) {
            ans = max(ans, (i128)k * x + b);
        }
        assert(LLONG_MIN <= ans && ans <= LLONG_MAX);
        return ans;
    };
    auto check = [&](const vector<pair<ll, ll>> &a) {
        LineHull h;
        vector<pair<ll, ll>> b;
        for (auto [k, v] : a) {
            h.add_line(k, v);
            b.push_back({k, v});
            for (ll x = 12; x >= -12; x--) {
                assert(h.query(x) == brute(b, x));
                queries++;
            }
        }
        for (ll x = -12; x <= 12; x++) {
            assert(h.query_mono(x) == brute(a, x));
            assert(h.query(-x) == brute(a, -x));
            queries += 2;
        }
        h.clear();
        assert(h.query(0) == LLONG_MIN);
        assert(h.query_mono(LLONG_MIN) == LLONG_MIN);
        h.add_line(-5, -7);
        assert(h.query(-2) == 3);
        assert(h.query_mono(-2) == 3);
        cases++;
    };

    check({});
    for (int n = 1; n <= 6; n++) {
        int total = 1;
        for (int i = 1; i <= n; i++) {
            total *= 5;
        }
        for (int mask = 0; mask < total; mask++) {
            vector<pair<ll, ll>> a;
            int x = mask;
            for (int i = 1; i <= n; i++) {
                a.push_back({(i - 1) / 2 - 1, x % 5 - 2});
                x /= 5;
            }
            check(a);
        }
    }

    mt19937_64 gen(96);
    for (int z = 1; z <= 2000; z++) {
        LineHull h;
        vector<pair<ll, ll>> a;
        ll k = -100, x = -200;
        for (int step = 1; step <= 100; step++) {
            k += gen() % 3;
            ll b = (ll)(gen() % 2000001) - 1000000;
            h.add_line(k, b);
            a.push_back({k, b});
            x += gen() % 3;
            assert(h.query_mono(x) == brute(a, x));
            ll y = (ll)(gen() % 1001) - 500;
            assert(h.query(y) == brute(a, y));
            queries += 2;
        }
        cases++;
    }

    LineHull edge;
    edge.add_line(0, LLONG_MIN);
    assert(edge.query(LLONG_MIN) == LLONG_MIN);
    edge.add_line(0, LLONG_MAX);
    assert(edge.query(LLONG_MAX) == LLONG_MAX);
    edge.clear();
    edge.add_line(LLONG_MIN, 0);
    edge.add_line(0, 0);
    edge.add_line(LLONG_MAX, 0);
    for (ll x : vector<ll>{0, 1}) {
        assert(edge.query(x) == brute({{LLONG_MIN, 0}, {0, 0}, {LLONG_MAX, 0}}, x));
    }
    edge.clear();
    edge.add_line(-1, LLONG_MIN);
    edge.add_line(0, LLONG_MIN);
    edge.add_line(1, LLONG_MAX);
    assert(edge.query(0) == LLONG_MAX);
    edge.clear();
    edge.add_line(0, 0);
    edge.add_line(LLONG_MAX, 0);
    assert(edge.query(LLONG_MIN) == 0);
    assert(edge.query_mono(LLONG_MIN) == 0);

    int n = 200000;
    LineHull h;
    for (int i = 1; i <= n; i++) {
        h.add_line(i, -(ll)i * i);
    }
    assert(h.h.size() == (size_t)n + 1);
    for (int i = 1; i <= n; i++) {
        ll x = (ll)i * 2;
        ll ans = (ll)i * i;
        assert(h.query_mono(x) == ans);
        assert(h.query(x) == ans);
        queries += 2;
    }
    h.add_line(n, 0);
    assert(h.query_mono((ll)n * 2) == (ll)n * n * 2);
    h.clear();
    for (int i = 1; i <= n; i++) {
        h.add_line(7, i);
    }
    assert(h.h.size() == 2);
    assert(h.query(-1) == n - 7);
    cout << "PASS " << cases << " cases, " << queries << " queries and 2 large cases\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
