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

struct PSTTreeKth {
    vector<array<int, 3>> tr;

    PSTTreeKth() : tr(1) {}

    int modify(int u, int l, int r, int x) {
        if (l == r) {
            return 0;
        }
        auto [ls, rs, cnt] = tr[u];
        int m = l + (r - l) / 2;
        if (x <= m) {
            cnt++;
            ls = modify(ls, l, m, x);
        } else {
            rs = modify(rs, m + 1, r, x);
        }
        tr.push_back({ls, rs, cnt});
        return (int)tr.size() - 1;
    }

    int kth(int a, int b, int c, int d, int l, int r, int k) const {
        if (l == r) {
            return l;
        }
        int m = l + (r - l) / 2;
        int cnt = tr[a][2] + tr[b][2] - tr[c][2] - tr[d][2];
        if (k <= cnt) {
            return kth(tr[a][0], tr[b][0], tr[c][0], tr[d][0], l, m, k);
        }
        return kth(tr[a][1], tr[b][1], tr[c][1], tr[d][1], m + 1, r, k - cnt);
    }
};
