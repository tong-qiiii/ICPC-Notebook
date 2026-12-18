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

struct PST {
    using Info = long long;
    vector<pair<int, int>> ch;
    vector<Info> tr;

    PST() : ch(1), tr(1) {}

    int build(const vector<Info> &a, int l, int r) {
        return modify(0, l, r, 0, {}, a.data());
    }

    int modify(int u, int l, int r, int x, Info v, const Info *a = nullptr) {
        auto [ls, rs] = ch[u];
        if (l < r) {
            int m = l + (r - l) / 2;
            if (a || x <= m) {
                ls = modify(ls, l, m, x, v, a);
            }
            if (a || x > m) {
                rs = modify(rs, m + 1, r, x, v, a);
            }
            v = tr[ls] + tr[rs];
        } else if (a) {
            v = a[l];
        }
        ch.emplace_back(ls, rs);
        tr.push_back(v);
        return (int)tr.size() - 1;
    }

    Info query(int u, int l, int r, int L, int R) const {
        if (!u || r < L || R < l) {
            return {};
        }
        if (L <= l && r <= R) {
            return tr[u];
        }
        auto [ls, rs] = ch[u];
        int m = l + (r - l) / 2;
        return query(ls, l, m, L, R) + query(rs, m + 1, r, L, R);
    }
};
