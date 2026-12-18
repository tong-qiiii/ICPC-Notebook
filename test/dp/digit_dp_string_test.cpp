#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <string>
#include <vector>
using namespace std;
using ll = long long;
using i128 = __int128;

namespace numdp {
#include "../../code/dp/digit_dp.hpp"
}
namespace strdp {
#include "../../code/dp/digit_dp_string.hpp"
}

void solve() {
    ll checks = 0;
    auto check = [&](i128 got, i128 want) {
        assert(got == want);
        checks++;
    };
    // Independently enumerate decimal digit sums for the supplied example hooks.
    ll count = 0;
    for (int x = 0; x <= 10000; x++) {
        int sum = 0;
        for (char c : to_string(x)) {
            sum += c - '0';
        }
        count += sum % 3 == 0;
        check(numdp::digit_count(x, 3, 1), count);
        check(strdp::digit_count("000" + to_string(x), 3, 1), count);
        i128 less = count;
        if (sum % 3 == 0) {
            less--;
        }
        check(strdp::digit_count(to_string(x), 3, 1, false), less);
    }
    mt19937 gen(20261218);
    for (int q = 1; q <= 20000; q++) {
        ll l = (int)(gen() % 10201) - 100;
        ll r = (int)(gen() % 10201) - 100;
        ll want = 0;
        if (l <= r && r >= 0) {
            want = r / 3 + 1;
            if (l > 0) {
                want -= (l - 1) / 3 + 1;
            }
        }
        check(numdp::digit_query(l, r, 3, 1), want);
        if (r >= 0) {
            check(strdp::digit_query("000" + to_string(max(0LL, l)), to_string(r), 3, 1), want);
        }
    }
    check(numdp::digit_count(LLONG_MAX, 3, 1), (i128)LLONG_MAX / 3 + 1);
    check(numdp::digit_query(LLONG_MIN, LLONG_MAX, 3, 1), (i128)LLONG_MAX / 3 + 1);
    check(numdp::digit_query(LLONG_MIN, 0, 3, 1), 1);
    check(numdp::digit_count(LLONG_MIN, 3, 1), 0);
    check(numdp::digit_query(LLONG_MIN, -1, 3, 1), 0);
    check(numdp::digit_query(LLONG_MAX, LLONG_MAX, 3, 1), LLONG_MAX % 3 == 0);
    check(strdp::digit_query("0000", "00", 3, 1), 1);
    check(strdp::digit_query("0010", "9", 3, 1), 0);
    i128 big = 1;
    for (int i = 1; i <= 30; i++) {
        big *= 10;
    }
    check(strdp::digit_count("1" + string(30, '0'), 3, 1), big / 3 + 1);
    check(strdp::digit_query(string(30, '9'), "1" + string(29, '0') + "1", 3, 1), 1);
    // Changing the initial state exercises memo reset between calls.
    for (int init = 1; init <= 3; init++) {
        ll want = 0;
        for (int x = 0; x <= 100; x++) {
            want += (x + init - 1) % 3 == 0;
        }
        check(numdp::digit_count(100, 3, init), want);
        check(strdp::digit_count("100", 3, init), want);
    }
    cout << "PASS digit_dp: " << checks << " checks\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
