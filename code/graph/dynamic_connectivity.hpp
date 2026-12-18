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

struct DynCon {
    vector<array<int, 3>> op;
    vector<vector<pair<int, int>>> g;
    vector<int> ans;
    RollbackDSU d;

    DynCon(int n) : op(1), g(), ans(1), d(n) {}

    void add(int type, int u, int v) {
        if (op.empty()) {
            op.resize(1);
        }
        if (u > v) {
            swap(u, v);
        }
        op.push_back({type, u, v});
    }

    void insert(int k, int l, int r, int ql, int qr, pair<int, int> e) {
        if (ql <= l && r <= qr) {
            g[k].push_back(e);
            return;
        }
        int mid = (l + r) / 2;
        if (ql <= mid) {
            insert(k * 2, l, mid, ql, qr, e);
        }
        if (qr > mid) {
            insert(k * 2 + 1, mid + 1, r, ql, qr, e);
        }
    }

    void dfs(int k, int l, int r) {
        int snap = d.snapshot();
        for (auto [u, v] : g[k]) {
            d.merge(u, v);
        }
        if (l == r) {
            auto [type, u, v] = op[l];
            if (type == 0) {
                ans.push_back(d.same(u, v));
            }
        } else {
            int mid = (l + r) / 2;
            dfs(k * 2, l, mid);
            dfs(k * 2 + 1, mid + 1, r);
        }
        d.rollback(snap);
    }

    vector<int> work() {
        int q = (int)op.size() - 1;
        ans.assign(1, 0);
        if (q <= 0) {
            return ans;
        }
        g.assign(4 * q + 4, {});
        map<pair<int, int>, pair<int, int>> mp;
        for (int i = 1; i <= q; i++) {
            auto [type, u, v] = op[i];
            if (type == 0) {
                continue;
            }
            auto &[cnt, l] = mp[{u, v}];
            if (cnt == 0) {
                l = i;
            }
            cnt += type;
            if (cnt == 0) {
                insert(1, 1, q, l, i - 1, {u, v});
                mp.erase({u, v});
            }
        }
        for (auto [e, state] : mp) {
            insert(1, 1, q, state.second, q, e);
        }
        dfs(1, 1, q);
        return ans;
    }
};
