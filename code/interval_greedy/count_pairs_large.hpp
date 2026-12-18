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

ll n;
vector<pair<ll, ll>> seg, a;

void init(ll n_) {
    n = n_;
    seg.assign(1, {0, 0});
    a.clear();
}

ll count_pairs_large() {
    a = seg;
    sort(a.begin() + 1, a.end());

    ll ans = 0;
    ll mn = n;
    for (int i = (int)a.size() - 1; i >= 1; i--) {
        mn = min(mn, a[i].second);
        ans += (a[i].first - a[i - 1].first) * (n - mn + 1);
    }
    return ans;
}
