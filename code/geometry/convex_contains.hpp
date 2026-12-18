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

struct ConvexContains {
    using P = pair<long long, long long>;
    const vector<P> &p;

    ConvexContains(const vector<P> &p) : p(p) {}

    int query(P q) {
        int n = (int)p.size() - 1;
        int ans = -1;
        for (int i = 1; i <= n; i++) {
            P a = p[i], b = p[i % n + 1];
            __int128 c = ((__int128)b.first - a.first) * ((__int128)q.second - a.second)
                       - ((__int128)b.second - a.second) * ((__int128)q.first - a.first);
            if (c < 0) {
                return -1;
            }
            if (c == 0 && min(a, b) <= q && q <= max(a, b)) {
                return 0;
            }
            if (c > 0) {
                ans = 1;
            }
        }
        return ans;
    }
};
