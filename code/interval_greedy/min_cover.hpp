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

int min_cover(ll L, ll R) {
    a = seg;
    sort(a.begin() + 1, a.end());

    if (L == R) {
        for (int i = 1; i < (int)a.size(); i++) {
            if (a[i].first <= L && L <= a[i].second) {
                return 1;
            }
        }
        return -1;
    }

    int i = 1;
    int ans = 0;
    ll cur = L;
    while (cur < R) {
        ll far = cur;
        while (i < (int)a.size() && a[i].first <= cur) {
            far = max(far, a[i].second);
            i++;
        }
        if (far == cur) {
            return -1;
        }
        cur = far;
        ans++;
    }
    return ans;
}
