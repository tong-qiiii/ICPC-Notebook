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
vector<ll> ans;

void init() {
    seg.assign(1, {0, 0});
    a.clear();
    ans.assign(1, 0);
}

bool cmp(const pair<ll, ll> &x, const pair<ll, ll> &y) {
    return x.second < y.second;
}

vector<ll> min_points() {
    a = seg;
    sort(a.begin() + 1, a.end(), cmp);
    ans.assign(1, 0);

    for (int i = 1; i < (int)a.size(); i++) {
        auto [l, r] = a[i];
        if (ans.size() == 1 || ans.back() < l) {
            ans.push_back(r);
        }
    }
    return ans;
}
