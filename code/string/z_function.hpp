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

vector<int> z;

void get_z(const vector<int> &s) {
    int n = max(0, (int)s.size() - 1);
    z.assign(n + 1, 0);
    if (!n) {
        return;
    }
    z[1] = n;
    for (int i = 2, l = 0, r = 0; i <= n; i++) {
        if (i <= r) {
            z[i] = min(r - i + 1, z[i - l + 1]);
        }
        while (i + z[i] <= n && s[z[i] + 1] == s[i + z[i]]) {
            z[i]++;
        }
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }
}

void get_z(const string &s) {
    vector<int> a(1);
    a.insert(a.end(), s.begin(), s.end());
    get_z(a);
}

vector<int> z_match(const string &s, const string &p) {
    vector<int> a(1), ans(1);
    a.insert(a.end(), p.begin(), p.end());
    a.push_back(256);
    a.insert(a.end(), s.begin(), s.end());
    get_z(a);
    int m = p.size();
    for (int i = m + 2; i < (int)a.size(); i++) {
        if (m && z[i] >= m) {
            ans.push_back(i - m - 1);
        }
    }
    return ans;
}
