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

struct Mo {
    using T = long long;
    vector<T> ans;

    Mo(const vector<int> &a, const vector<pair<int, int>> &q) : ans(q.size()) {
        T now = 0;
        auto add = [&](int p) {
            now += a[p];
        };
        auto del = [&](int p) {
            now -= a[p];
        };

        int n = (int)a.size() - 1, m = (int)q.size() - 1;
        int B = max(1, int(n / sqrt(max(1, m))));
        vector<array<int, 3>> ord;
        for (int i = 1; i <= m; i++) {
            auto [l, r] = q[i];
            int b = (l - 1) / B;
            if (b & 1) {
                r = -r;
            }
            ord.push_back({b, r, i});
        }
        sort(ord.begin(), ord.end());

        int L = 1, R = 0;
        for (auto [b, key, i] : ord) {
            auto [l, r] = q[i];
            while (L > l) {
                add(--L);
            }
            while (R < r) {
                add(++R);
            }
            while (L < l) {
                del(L++);
            }
            while (R > r) {
                del(R--);
            }
            ans[i] = now;
        }
    }
};
