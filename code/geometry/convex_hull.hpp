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

struct ConvexHull {
    using P = pair<long long, long long>;
    vector<P> h;

    __int128 cross(P a, P b, P c) {
        return ((__int128)b.first - a.first) * ((__int128)c.second - a.second)
             - ((__int128)b.second - a.second) * ((__int128)c.first - a.first);
    }

    ConvexHull(vector<P> a, bool keep = false) : h(1) {
        sort(a.begin() + 1, a.end());
        a.erase(unique(a.begin() + 1, a.end()), a.end());
        int n = (int)a.size() - 1;
        bool line = true;
        for (int d = 0; d < 2; d++) {
            int k = h.size();
            for (int i = 1; i <= n; i++) {
                while ((int)h.size() > k + 1) {
                    int m = h.size() - 1;
                    __int128 c = cross(h[m - 1], h[m], a[i]);
                    line = line && c == 0;
                    if (c > 0 || (keep && c == 0)) {
                        break;
                    }
                    h.pop_back();
                }
                h.push_back(a[i]);
            }
            if (n <= 1 || (keep && line)) {
                return;
            }
            h.pop_back();
            reverse(a.begin() + 1, a.end());
        }
    }
};
