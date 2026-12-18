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

int cnt;
vector<pair<ll, ll>> seg;
vector<int> id, bel;
priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> q;

void init() {
    cnt = 0;
    seg.assign(1, {0, 0});
    id.assign(1, 0);
    bel.assign(1, 0);
    q = {};
}

bool cmp(int x, int y) {
    return seg[x] < seg[y];
}

int interval_group() {
    int n = (int)seg.size() - 1;
    cnt = 0;
    id.resize(n + 1);
    iota(id.begin(), id.end(), 0);
    sort(id.begin() + 1, id.end(), cmp);
    bel.assign(n + 1, 0);
    q = {};

    for (int j = 1; j <= n; j++) {
        int i = id[j];
        auto [l, r] = seg[i];
        int g;
        if (!q.empty() && q.top().first < l) {
            g = q.top().second;
            q.pop();
        } else {
            g = ++cnt;
        }
        bel[i] = g;
        q.push({r, g});
    }
    return cnt;
}
