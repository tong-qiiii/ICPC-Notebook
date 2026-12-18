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

struct MoRollbackDelete {
    vector<int> ans;

    MoRollbackDelete(const vector<int> &a, const vector<pair<int, int>> &q)
        : ans(q.size()) {
        int n = (int)a.size() - 1, m = (int)q.size() - 1;
        int B = max(1, int(n / sqrt(max(1, m))));
        vector<vector<array<int, 3>>> ord((n + B - 1) / B + 1);
        for (int i = 1; i <= m; i++) {
            auto [l, r] = q[i];
            ord[(l - 1) / B + 1].push_back({r, l, i});
        }

        vector<int> cnt(n + 2);
        for (int i = 1; i <= n; i++) {
            cnt[a[i]]++;
        }
        int now = 1;
        while (cnt[now]) {
            now++;
        }
        auto del = [&](int p) {
            if (--cnt[a[p]] == 0) {
                now = min(now, a[p]);
            }
        };
        auto undo = [&](int p) {
            cnt[a[p]]++;
        };

        int L = 1;
        for (int b = 1; b < (int)ord.size(); b++) {
            sort(ord[b].rbegin(), ord[b].rend());
            while (L <= (b - 1) * B) {
                del(L++);
            }
            int base = now, R = n;
            for (auto [r, l, i] : ord[b]) {
                while (R > r) {
                    del(R--);
                }
                int old = now;
                for (int p = L; p < l; p++) {
                    del(p);
                }
                ans[i] = now;
                for (int p = l - 1; p >= L; p--) {
                    undo(p);
                }
                now = old;
            }
            while (R < n) {
                undo(++R);
            }
            now = base;
        }
    }
};
