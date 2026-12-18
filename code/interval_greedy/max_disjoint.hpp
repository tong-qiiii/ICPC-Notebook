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

vector<pair<ll, ll>> seg, a;

void init() {
    seg.assign(1, {0, 0});
    a.clear();
}

bool cmp(const pair<ll, ll> &x, const pair<ll, ll> &y) {
    return x.second < y.second;
}

int max_disjoint() {
    a = seg;
    sort(a.begin() + 1, a.end(), cmp);

    int ans = 0;
    ll last = 0;
    for (int i = 1; i < (int)a.size(); i++) {
        auto [l, r] = a[i];
        if (ans == 0 || last < l) {
            ans++;
            last = r;
        }
    }
    return ans;
}
