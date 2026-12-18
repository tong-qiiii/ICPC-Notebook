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

struct PlugDP {
    using ull = unsigned long long;
    int n, m, last;
    vector<string> g;
    unordered_map<ull, long long> f, h;

    PlugDP(const vector<string> &a)
        : n((int)a.size() - 1), m(0), last(0), g(), f(), h() {
        if (n > 0) {
            m = (int)a[1].size() - 1;
        }
        bool rev = n < m;
        if (rev) {
            swap(n, m);
        }
        assert(m <= 31);
        g.assign(n + 2, string(m + 2, '#'));
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (rev) {
                    g[i][j] = a[j][i];
                } else {
                    g[i][j] = a[i][j];
                }
                if (g[i][j] != '#') {
                    last = i * m + j;
                }
            }
        }
    }

    int get(ull s, int p) {
        return s >> (2 * p) & 3;
    }

    int mate(ull s, int p) {
        int d = 1, bal = 0;
        if (get(s, p) == 2) {
            d = -1;
        }
        for (int k = p; ; k += d) {
            int x = get(s, k);
            bal += (x == 1) - (x == 2);
            if (bal == 0) {
                return k;
            }
        }
    }

    long long work() {
        f = {{0, 1}};
        if (last == 0) {
            return 0;
        }
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                h.clear();
                int p = 2 * (j - 1), q = 2 * j;
                for (auto [state, cnt] : f) {
                    ull s = state << (2 * (j == 1));
                    int x = get(s, j - 1), y = get(s, j);
                    ull t = s ^ (ull(x) << p) ^ (ull(y) << q);
                    if (g[i][j] == '#') {
                        if (x == 0 && y == 0) {
                            h[t] += cnt;
                        }
                    } else if (x == 0 && y == 0) {
                        if (g[i + 1][j] != '#' && g[i][j + 1] != '#') {
                            h[t | (1ULL << p) | (2ULL << q)] += cnt;
                        }
                    } else if (x == 0 || y == 0) {
                        if (g[i + 1][j] != '#') {
                            h[t | (ull(x + y) << p)] += cnt;
                        }
                        if (g[i][j + 1] != '#') {
                            h[t | (ull(x + y) << q)] += cnt;
                        }
                    } else {
                        if (x == 1 && y == 2 && (i * m + j != last || t != 0)) {
                            continue;
                        }
                        if (x == y) {
                            int k = mate(s, j - (x == 2));
                            t ^= 3ULL << (2 * k);
                        }
                        h[t] += cnt;
                    }
                }
                f.swap(h);
            }
        }
        return f[0];
    }
};
