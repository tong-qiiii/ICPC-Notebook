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

struct MoSecond {
    using T = long long;
    using Events = vector<vector<array<int, 3>>>;
    vector<T> ans;

    MoSecond(const vector<int> &a, const vector<pair<int, int>> &q)
        : ans(q.size()) {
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

        Events left(n + 1), right(n + 1);
        int L = 1, R = 0;
        for (auto [b, key, i] : ord) {
            auto [l, r] = q[i];
            left[min(L, l)].push_back({r + 1, R + 1, i});
            if (l < L) {
                right[R].push_back({L, l, i});
            }
            if (l > L) {
                right[r].push_back({L, l, i});
            }
            L = l;
            R = r;
        }

        auto scan = [&](const Events &e, int x, int d) {
            vector<T> sum(n + 2);
            vector<int> cnt(n + 1);
            auto query = [&](int p) -> T {
                return cnt[a[p]];
            };
            for (; x >= 1 && x <= n; x += d) {
                for (auto [u, v, i] : e[x]) {
                    T s = 0;
                    for (int j = min(u, v); j < max(u, v); j++) {
                        s += query(j);
                    }
                    if (u > v) {
                        s = -s;
                    }
                    ans[i] += s;
                }
                sum[x] = sum[x - d] + query(x);
                cnt[a[x]]++;
            }
            return sum;
        };

        auto pre = scan(left, 1, 1);
        auto suf = scan(right, n, -1);
        T cross = 0;
        for (auto [b, key, i] : ord) {
            auto [l, r] = q[i];
            cross += ans[i];
            ans[i] = pre[r] + suf[l] - pre[n] + cross;
        }
    }
};
