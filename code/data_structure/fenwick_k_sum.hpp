#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
using ll = long long;
#endif
#ifndef ull
using ull = unsigned long long;
#endif
#ifndef db
using db = double;
#endif
using i128 = __int128;

struct FenwickKSum {
    using ll = long long;
    using i128 = __int128;

    int n, pw;
    ll cnt;
    i128 sum;
    vector<ll> a, c;
    vector<i128> s;

    FenwickKSum(vector<ll> v = {0})
        : n(0), pw(1), cnt(0), sum(0), a(std::move(v)), c(), s() {
        sort(a.begin() + 1, a.end());
        a.erase(unique(a.begin() + 1, a.end()), a.end());
        n = (int)a.size() - 1;
        c.resize(n + 1);
        s.resize(n + 1);
        while (pw <= n / 2) {
            pw *= 2;
        }
    }

    void modify(ll x, ll d = 1) {
        cnt += d;
        sum += (i128)x * d;
        int p = lower_bound(a.begin() + 1, a.end(), x) - a.begin();
        for (int i = p; i <= n; i += i & -i) {
            c[i] += d;
            s[i] += (i128)x * d;
        }
    }

    pair<ll, i128> prefix(ll x) const {
        int p = upper_bound(a.begin() + 1, a.end(), x) - a.begin() - 1;
        ll cnt = 0;
        i128 ans = 0;
        for (int i = p; i > 0; i -= i & -i) {
            cnt += c[i];
            ans += s[i];
        }
        return {cnt, ans};
    }

    pair<ll, i128> query(ll k) const {
        if (k == 0) {
            return {0, 0};
        }
        int p = 0;
        i128 ans = 0;
        for (int d = pw; d > 0; d >>= 1) {
            int q = p + d;
            if (q <= n && c[q] < k) {
                p = q;
                k -= c[q];
                ans += s[q];
            }
        }
        return {a[p + 1], ans + (i128)k * a[p + 1]};
    }
};
