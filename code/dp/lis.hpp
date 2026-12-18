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

int n, len;
vector<ll> d;
vector<int> pos, pre, ans;

vector<int> lis(const vector<ll> &a, bool strict = true) {
    n = max(0, (int)a.size() - 1);
    len = 0;
    d.assign(n + 1, 0);
    pos.assign(n + 1, 0);
    pre.assign(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        int k;
        if (strict) {
            k = lower_bound(d.begin() + 1, d.begin() + len + 1, a[i]) - d.begin();
        } else {
            k = upper_bound(d.begin() + 1, d.begin() + len + 1, a[i]) - d.begin();
        }
        pre[i] = pos[k - 1];
        d[k] = a[i];
        pos[k] = i;
        len = max(len, k);
    }

    ans.assign(len + 1, 0);
    int u = pos[len];
    for (int i = len; i >= 1; i--) {
        ans[i] = u;
        u = pre[u];
    }
    return ans;
}
