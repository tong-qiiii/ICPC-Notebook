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

struct MoUpdates {
    using T = long long;
    vector<T> ans;

    MoUpdates(vector<int> a, vector<pair<int, int>> c,
              const vector<array<int, 3>> &q) : ans(q.size()) {
        T now = 0;
        auto add = [&](int v) {
            now += v;
        };
        auto del = [&](int v) {
            now -= v;
        };

        int n = (int)a.size() - 1;
        int B = max(1, int(cbrt(1LL * n * n)));
        vector<array<int, 4>> ord;
        for (int i = 1; i < (int)q.size(); i++) {
            auto [l, r, t] = q[i];
            int x = (l - 1) / B, y = (r - 1) / B;
            if ((x + y) & 1) {
                t = -t;
            }
            ord.push_back({x, y, t, i});
        }
        sort(ord.begin(), ord.end());

        int L = 1, R = 0, k = 0;
        auto change = [&](int i) {
            auto &[p, v] = c[i];
            bool in = L <= p && p <= R;
            if (in) {
                del(a[p]);
            }
            swap(a[p], v);
            if (in) {
                add(a[p]);
            }
        };

        for (auto [x, y, key, i] : ord) {
            auto [l, r, t] = q[i];
            while (L > l) {
                add(a[--L]);
            }
            while (R < r) {
                add(a[++R]);
            }
            while (L < l) {
                del(a[L++]);
            }
            while (R > r) {
                del(a[R--]);
            }
            while (k < t) {
                change(++k);
            }
            while (k > t) {
                change(k--);
            }
            ans[i] = now;
        }
    }
};
