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

int n = 0, ans = 0;
vector<int> d1(1), d2(1);

void calc(const string &s, vector<int> &d, int k) {
    int l = 1, r = 0;
    for (int i = 1; i <= n; i++) {
        d[i] = 1 - k;
        if (i <= r) {
            d[i] = min(d[l + r - i + k], r - i + 1);
        }
        while (i - d[i] - k >= 1 && i + d[i] <= n &&
               s[i - d[i] - k] == s[i + d[i]]) {
            d[i]++;
        }
        if (i + d[i] - 1 > r) {
            l = i - d[i] + 1 - k;
            r = i + d[i] - 1;
        }
        ans = max(ans, 2 * d[i] - 1 + k);
    }
}

void manacher(string s) {
    n = s.size();
    ans = 0;
    d1.assign(n + 1, 0);
    d2.assign(n + 1, 0);
    s = " " + s;
    calc(s, d1, 0);
    calc(s, d2, 1);
}

bool is_pal(int l, int r) {
    if (l > r) {
        return true;
    }
    int len = r - l + 1, mid = l + len / 2;
    if (len % 2 == 1) {
        return d1[mid] >= len / 2 + 1;
    }
    return d2[mid] >= len / 2;
}
