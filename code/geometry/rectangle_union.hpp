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

int n, m;
vector<array<ll, 4>> a, e;
vector<ll> y;
vector<int> cnt;
vector<i128> len;
i128 ans;

void pull(int u, int l, int r) {
    if (cnt[u]) {
        len[u] = (i128)y[r + 1] - y[l];
    } else if (l == r) {
        len[u] = 0;
    } else {
        len[u] = len[u * 2] + len[u * 2 + 1];
    }
}

void add(int u, int l, int r, int L, int R, int d) {
    if (L <= l && r <= R) {
        cnt[u] += d;
    } else {
        int mid = l + (r - l) / 2;
        if (L <= mid) {
            add(u * 2, l, mid, L, R, d);
        }
        if (R > mid) {
            add(u * 2 + 1, mid + 1, r, L, R, d);
        }
    }
    pull(u, l, r);
}

i128 area() {
    n = max(0, (int)a.size() - 1);
    ans = 0;
    e.resize(1);
    y.assign(1, 0);
    for (int i = 1; i <= n; i++) {
        auto [x1, y1, x2, y2] = a[i];
        if (x1 > x2) {
            swap(x1, x2);
        }
        if (y1 > y2) {
            swap(y1, y2);
        }
        if (x1 == x2 || y1 == y2) {
            continue;
        }
        e.push_back({x1, y1, y2, 1});
        e.push_back({x2, y1, y2, -1});
        y.push_back(y1);
        y.push_back(y2);
    }
    sort(y.begin() + 1, y.end());
    y.erase(unique(y.begin() + 1, y.end()), y.end());
    m = (int)y.size() - 1;
    cnt.assign(4 * m + 4, 0);
    len.assign(4 * m + 4, 0);
    sort(e.begin() + 1, e.end());
    for (int i = 1; i < (int)e.size(); i++) {
        auto [x, l, r, d] = e[i];
        if (i > 1) {
            ans += len[1] * ((i128)x - e[i - 1][0]);
        }
        int L = lower_bound(y.begin() + 1, y.end(), l) - y.begin();
        int R = lower_bound(y.begin() + 1, y.end(), r) - y.begin();
        add(1, 1, m - 1, L, R - 1, d);
    }
    return ans;
}
