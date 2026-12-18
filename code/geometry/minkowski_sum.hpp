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

struct Minkowski {
    using P = pair<long long, long long>;
    using V = pair<__int128, __int128>;
    vector<P> h;

    Minkowski(vector<P> a, vector<P> b) : h(1) {
        if (a.size() <= 1 || b.size() <= 1) {
            return;
        }
        init(a);
        init(b);
        int n = (int)a.size() - 2, m = (int)b.size() - 2;
        int i = 1, j = 1;
        do {
            h.push_back({(long long)((__int128)a[i].first + b[j].first),
                         (long long)((__int128)a[i].second + b[j].second)});
            int c;
            if (i > n) {
                c = 1;
            } else if (j > m) {
                c = -1;
            } else {
                c = cmp(sub(a[i + 1], a[i]), sub(b[j + 1], b[j]));
            }
            if (c <= 0) {
                i++;
            }
            if (c >= 0) {
                j++;
            }
        } while (i <= n || j <= m);
    }

    void init(vector<P> &a) {
        rotate(a.begin() + 1,
               min_element(a.begin() + 1, a.end(), [](P a, P b) {
                   return make_pair(a.second, a.first) <
                          make_pair(b.second, b.first);
               }), a.end());
        if (a.size() > 2) {
            a.push_back(a[1]);
        }
    }

    V sub(P a, P b) {
        return {(__int128)a.first - b.first,
                (__int128)a.second - b.second};
    }

    int half(V a) {
        return a.second < 0 || (a.second == 0 && a.first < 0);
    }

    int cmp(V a, V b) {
        if (half(a) != half(b)) {
            return half(a) - half(b);
        }
        __int128 c = a.first * b.second - a.second * b.first;
        return (c < 0) - (c > 0);
    }
};
