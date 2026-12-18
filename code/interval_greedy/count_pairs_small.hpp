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

int n;
vector<pair<int, int>> seg;
vector<int> mn;

void init(int n_) {
    n = n_;
    seg.assign(1, {0, 0});
}

ll count_pairs_small() {
    mn.assign(n + 2, n + 1);
    for (int i = 1; i < (int)seg.size(); i++) {
        auto [l, r] = seg[i];
        mn[l] = min(mn[l], r);
    }

    ll ans = 0;
    for (int l = n; l >= 1; l--) {
        mn[l] = min(mn[l], mn[l + 1]);
        ans += n - mn[l] + 1;
    }
    return ans;
}
