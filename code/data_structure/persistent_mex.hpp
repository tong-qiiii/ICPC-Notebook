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

struct PSTMex {
    int n;
    vector<int> root;
    vector<array<int, 3>> tr;

    PSTMex(const vector<int> &a) : n((int)a.size() - 1), root(n + 1), tr(1) {
        for (int i = 1; i <= n; i++) {
            root[i] = root[i - 1];
            if (0 <= a[i] && a[i] < n) {
                root[i] = modify(root[i], 0, n, a[i], i);
            }
        }
    }

    int modify(int u, int l, int r, int x, int pos) {
        auto [ls, rs, mn] = tr[u];
        if (l < r) {
            int m = l + (r - l) / 2;
            if (x <= m) {
                ls = modify(ls, l, m, x, pos);
            } else {
                rs = modify(rs, m + 1, r, x, pos);
            }
            pos = min(tr[ls][2], tr[rs][2]);
        }
        tr.push_back({ls, rs, pos});
        return (int)tr.size() - 1;
    }

    int mex(int u, int l, int r, int L) const {
        if (!u || l == r) {
            return l;
        }
        auto [ls, rs, mn] = tr[u];
        int m = l + (r - l) / 2;
        if (tr[ls][2] < L) {
            return mex(ls, l, m, L);
        }
        return mex(rs, m + 1, r, L);
    }

    int query(int l, int r) const {
        return mex(root[r], 0, n, l);
    }
};
