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

int n, L, R;
ll k;
vector<ll> a;

void init(int n_, ll k_) {
    n = n_;
    k = k_;
    a.assign(n + 1, 0);
    L = R = 0;
}

bool too_small(int l, int r) {
    return (i128)a[l] + a[r] < k;
}

bool too_large(int l, int r) {
    return (i128)a[l] + a[r] > k;
}

int update(int l, int r) {
    L = l;
    R = r;
    return 0;
}

bool two_ends() {
    L = R = 0;
    bool found = false;
    int l = 1, r = n;
    while (l < r) {
        if (too_small(l, r)) {
            l++;
        } else if (too_large(l, r)) {
            r--;
        } else {
            found = true;
            int d = update(l, r);
            if (d == 0) {
                return true;
            }
            if (d > 0) {
                l++;
            } else {
                r--;
            }
        }
    }
    return found;
}
