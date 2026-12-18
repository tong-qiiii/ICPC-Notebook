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

struct PSTColor {
    int n;
    vector<int> root;
    vector<array<int, 3>> tr;

    PSTColor(const vector<int> &a) : n((int)a.size() - 1), root(n + 1), tr(1) {
        map<int, int> last;
        for (int i = 1; i <= n; i++) {
            int &x = last[a[i]];
            root[i] = root[i - 1];
            if (x) {
                root[i] = add(root[i], 1, n, x);
            }
            x = i;
        }
    }

    int add(int u, int l, int r, int x) {
        auto [ls, rs, sum] = tr[u];
        if (l < r) {
            int m = l + (r - l) / 2;
            if (x <= m) {
                ls = add(ls, l, m, x);
            } else {
                rs = add(rs, m + 1, r, x);
            }
        }
        tr.push_back({ls, rs, sum + 1});
        return (int)tr.size() - 1;
    }

    int suffix(int u, int l, int r, int x) const {
        auto [ls, rs, sum] = tr[u];
        if (!u || x <= l) {
            return sum;
        }
        int m = l + (r - l) / 2;
        if (x > m) {
            return suffix(rs, m + 1, r, x);
        }
        return tr[rs][2] + suffix(ls, l, m, x);
    }

    int query(int l, int r) const {
        return r - l + 1 - suffix(root[r], 1, n, l);
    }
};
