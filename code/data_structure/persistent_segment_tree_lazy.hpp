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
    using Tag = long long;
    vector<tuple<int, int, Info, Tag>> tr;

    PST() : tr(1) {}

    Info apply(Info v, Tag t, int len) const {
        return v + t * len;
    }

    int node(int ls, int rs, Info v, Tag t = {}) {
        tr.emplace_back(ls, rs, v, t);
        return (int)tr.size() - 1;
    }

    int pull(int ls, int rs) {
        return node(ls, rs, get<2>(tr[ls]) + get<2>(tr[rs]));
    }

    int build(const vector<Info> &a, int l, int r) {
        if (l == r) {
            return node(0, 0, a[l]);
        }
        int m = l + (r - l) / 2;
        return pull(build(a, l, m), build(a, m + 1, r));
    }

    int modify(int u, int l, int r, int L, int R, Tag d, Tag up = {}) {
        auto [ls, rs, v, t] = tr[u];
        if (L <= l && r <= R) {
            up = up + d;
        } else if (L <= r && l <= R) {
            up = t + up;
            int m = l + (r - l) / 2;
            ls = modify(ls, l, m, L, R, d, up);
            rs = modify(rs, m + 1, r, L, R, d, up);
            return pull(ls, rs);
        }
        if (up == Tag{}) {
            return u;
        }
        return node(ls, rs, apply(v, up, r - l + 1), t + up);
    }

    Info query(int u, int l, int r, int L, int R, Tag up = {}) const {
        if (r < L || R < l) {
            return {};
        }
        auto [ls, rs, v, t] = tr[u];
        if (L <= l && r <= R) {
            return apply(v, up, r - l + 1);
        }
        up = t + up;
        int m = l + (r - l) / 2;
        return query(ls, l, m, L, R, up) + query(rs, m + 1, r, L, R, up);
    }
};
