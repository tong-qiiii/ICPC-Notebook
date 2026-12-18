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

struct MoMaxSpan {
    vector<int> ans;

    MoMaxSpan(const vector<int> &a, const vector<pair<int, int>> &q, int V = 0)
        : ans(q.size()) {
        int n = (int)a.size() - 1, m = (int)q.size() - 1;
        int B = max(1, int(n / sqrt(max(1, m))));
        vector<vector<array<int, 3>>> ord((n + B - 1) / B + 1);
        for (int i = 1; i <= m; i++) {
            auto [l, r] = q[i];
            ord[(l - 1) / B + 1].push_back({r, l, i});
        }

        vector<int> first(max(n, V) + 1, n + 1), last(first.size());
        int p = n;
        for (int b = (int)ord.size() - 1; b >= 1; b--) {
            sort(ord[b].begin(), ord[b].end());
            int end = b * B, R = end - B, now = 0;
            while (p > end) {
                first[a[p]] = p;
                p--;
            }
            for (auto [r, l, i] : ord[b]) {
                while (R < r) {
                    int v = a[++R];
                    last[v] = R;
                    now = max(now, R - first[v]);
                }
                ans[i] = now;
                for (int j = l; j <= min(end, r); j++) {
                    ans[i] = max(ans[i], last[a[j]] - j);
                }
            }
        }
    }
};
