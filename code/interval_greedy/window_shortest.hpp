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

int n, ans;
ll k, sum;
vector<ll> a;

void init(int n_, ll k_) {
    n = n_;
    k = k_;
    a.assign(n + 1, 0);
    sum = 0;
    ans = -1;
}

void add(int p) {
    sum += a[p];
}

void del(int p) {
    sum -= a[p];
}

bool ok() {
    return sum >= k;
}

void update(int l, int r) {
    if (ans == -1 || r - l + 1 < ans) {
        ans = r - l + 1;
    }
}

int window_shortest() {
    sum = 0;
    ans = -1;
    int l = 1;
    for (int r = 1; r <= n; r++) {
        add(r);
        while (l <= r && ok()) {
            update(l, r);
            del(l);
            l++;
        }
    }
    return ans;
}
