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
vector<ll> f;

void sos(bool sup = false, bool inv = false) {
    for (int b = 1; b < (1 << n); b <<= 1) {
        for (int s = 0; s < (1 << n); s++) {
            if (s & b) {
                continue;
            }
            int x = s | b, y = s;
            if (sup) {
                swap(x, y);
            }
            if (inv) {
                f[x] -= f[y];
            } else {
                f[x] += f[y];
            }
        }
    }
}
