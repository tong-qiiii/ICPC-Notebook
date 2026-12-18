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

const int MAXC = 200000;
int n;
vector<int> a;
bitset<MAXC + 1> dp;

void subset_sum() {
    dp = 1;
    for (int i = 1; i <= n; i++) {
        dp |= dp << a[i];
    }
}
