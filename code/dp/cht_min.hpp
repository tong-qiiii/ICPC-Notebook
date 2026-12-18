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

int l = 1;
vector<pair<i128, i128>> q(1);

void init() {
    l = 1;
    q.resize(1);
}

i128 val(int i, ll x) {
    return q[i].first * x + q[i].second;
}

bool bad(int r, ll k, ll b) {
    auto [k1, b1] = q[r - 1];
    auto [k2, b2] = q[r];
    return (b2 - b1) * (k2 - k) >= (b - b2) * (k1 - k2);
}

void add(ll k, ll b) {
    int r = (int)q.size() - 1;
    if (l <= r && q[r].first == k) {
        if (q[r].second <= b) {
            return;
        }
        r--;
    }
    while (l < r && bad(r, k, b)) {
        r--;
    }
    q.resize(r + 1);
    q.push_back({k, b});
}

ll query(ll x) {
    while (l + 1 < (int)q.size() && val(l + 1, x) <= val(l, x)) {
        l++;
    }
    return val(l, x);
}
