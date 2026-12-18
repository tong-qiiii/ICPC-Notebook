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

const double EPS = 1e-9;
int n, m;
vector<vector<double>> a, b;
vector<double> ans;
vector<int> pos;

int gauss() {
    b = a;
    ans.assign(m + 1, 0);
    pos.assign(m + 1, 0);
    int r = 0;
    for (int c = 1; c <= m && r < n; c++) {
        int k = r + 1;
        for (int i = r + 1; i <= n; i++) {
            if (abs(b[i][c]) > abs(b[k][c])) {
                k = i;
            }
        }
        if (abs(b[k][c]) <= EPS) {
            continue;
        }

        swap(b[++r], b[k]);
        pos[c] = r;
        double t = b[r][c];
        for (int j = c; j <= m + 1; j++) {
            b[r][j] /= t;
        }
        for (int i = 1; i <= n; i++) {
            if (i == r) {
                continue;
            }
            t = b[i][c];
            for (int j = c; j <= m + 1; j++) {
                b[i][j] -= t * b[r][j];
            }
        }
    }

    for (int i = r + 1; i <= n; i++) {
        if (abs(b[i][m + 1]) > EPS) {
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
