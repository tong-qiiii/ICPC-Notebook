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
int n, m;
vector<bitset<N>> a, b;
bitset<N> ans;
vector<int> pos;

int gauss() {
    b = a;
    ans.reset();
    pos.assign(m + 1, 0);
    int r = 0;
    for (int c = 1; c <= m && r < n; c++) {
        int k = r + 1;
        while (k <= n && !b[k][c]) {
            k++;
        }
        if (k > n) {
            continue;
        }

        swap(b[++r], b[k]);
        pos[c] = r;
        for (int i = 1; i <= n; i++) {
            if (i != r && b[i][c]) {
                b[i] ^= b[r];
            }
        }
    }

    for (int i = r + 1; i <= n; i++) {
        if (b[i][m + 1]) {
            return -1;
        }
    }
    for (int c = 1; c <= m; c++) {
        if (pos[c] != 0) {
            ans[c] = b[pos[c]][m + 1];
        }
    }
    return r;
}
