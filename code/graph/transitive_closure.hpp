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

const int N = 2005;
int n;
vector<bitset<N>> reach;

void add(int u, int v) {
    reach[u][v] = 1;
}

void closure() {
    for (int k = 1; k <= n; ++k) {
        for (int u = 1; u <= n; ++u) {
            if (reach[u][k]) {
                reach[u] |= reach[k];
            }
        }
    }
}
