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

struct MoRollbackAdd {
    vector<int> ans;

    MoRollbackAdd(const vector<int> &a, const vector<pair<int, int>> &q)
        : ans(q.size()) {
        int n = (int)a.size() - 1, m = (int)q.size() - 1;
        int B = max(1, int(n / sqrt(max(1, m))));
        vector<vector<array<int, 3>>> ord((n + B - 1) / B + 1);
        for (int i = 1; i <= m; i++) {
            auto [l, r] = q[i];
            ord[(l - 1) / B + 1].push_back({r, l, i});
        }

        for (int b = 1; b < (int)ord.size(); b++) {
            sort(ord[b].begin(), ord[b].end());
            int end = b * B, R = end, now = 0;
            vector<int> cnt(n + 1);
            auto add_right = [&](int p) {
                now = max(now, ++cnt[a[p]]);
            };
            auto add_left = add_right;
            auto undo = [&](int p) {
                cnt[a[p]]--;
            };

            for (auto [r, l, i] : ord[b]) {
                while (R < r) {
                    add_right(++R);
                }
                int old = now, x = min(end, r);
                for (int p = x; p >= l; p--) {
                    add_left(p);
                }
                ans[i] = now;
                for (int p = l; p <= x; p++) {
                    undo(p);
                }
                now = old;
            }
        }
    }
};
