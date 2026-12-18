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

struct Hash2 {
    using ll = long long;
    using Hash = array<ll, 3>;
    Hash mod;
    ll base;
    vector<Hash> h, p;

    Hash2(string s = "") : mod{0, 1000000007, 1000000009}, base(911382323), h(s.size() + 1), p(s.size() + 1, {0, 1, 1}) {
        s = " " + s;
        for (int i = 1; i < (int)s.size(); i++) {
            for (int j = 1; j <= 2; j++) {
                h[i][j] = (h[i - 1][j] * base + (unsigned char)s[i] + 1) % mod[j];
                p[i][j] = p[i - 1][j] * base % mod[j];
            }
        }
    }

    void build(const string &s) {
        *this = Hash2(s);
    }

    Hash get(int l, int r) const {
        Hash ans{};
        if (l > r) {
            return ans;
        }
        for (int j = 1; j <= 2; j++) {
            ans[j] = (h[r][j] - h[l - 1][j] * p[r - l + 1][j] % mod[j] + mod[j]) % mod[j];
        }
        return ans;
    }

    bool equal(int l1, int r1, int l2, int r2) const {
        return r1 - l1 == r2 - l2 && get(l1, r1) == get(l2, r2);
    }

    Hash merge(Hash a, Hash b, int len) const {
        for (int j = 1; j <= 2; j++) {
            a[j] = (a[j] * p[len][j] + b[j]) % mod[j];
        }
        return a;
    }
};
