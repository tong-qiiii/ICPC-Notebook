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
string s;
vector<pair<int, int>> ans;

void duval() {
    ans.assign(1, {0, 0});
    int i = 1;
    while (i <= n) {
        int j = i + 1, k = i;
        while (j <= n && (unsigned char)s[k] <= (unsigned char)s[j]) {
            if (s[k] == s[j]) {
                k++;
            } else {
                k = i;
            }
            j++;
        }
        int len = j - k;
        while (i <= k) {
            ans.push_back({i, i + len - 1});
            i += len;
        }
    }
}
