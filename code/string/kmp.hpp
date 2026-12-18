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
string p;
vector<int> pi;

void build(const string &s) {
    n = s.size();
    p = " " + s;
    pi.assign(n + 1, 0);
    for (int i = 2, j = 0; i <= n; i++) {
        while (j && p[i] != p[j + 1]) {
            j = pi[j];
        }
        if (p[i] == p[j + 1]) {
            j++;
        }
        pi[i] = j;
    }
}

vector<int> match(const string &s) {
    vector<int> ans(1);
    if (!n) {
        return ans;
    }
    int i = 0, j = 0;
    for (char c : s) {
        i++;
        while (j && c != p[j + 1]) {
            j = pi[j];
        }
        if (c == p[j + 1]) {
            j++;
        }
        if (j == n) {
            ans.push_back(i - n + 1);
            j = pi[j];
        }
    }
    return ans;
}
