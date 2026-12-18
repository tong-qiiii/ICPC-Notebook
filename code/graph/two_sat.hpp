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

struct TwoSAT {
    int n;
    vector<vector<int>> g;
    vector<int> assignment;

    TwoSAT(int n = 0) : n(n), g(2 * n + 1), assignment(n + 1) {}

    void either(int x, bool a, int y, bool b) {
        g[2 * x - !a].push_back(2 * y - b);
        g[2 * y - !b].push_back(2 * x - a);
    }

    void force(int x, bool a) {
        g[2 * x - !a].push_back(2 * x - a);
    }

    void eq(int x, int y) {
        either(x, 0, y, 1);
        either(x, 1, y, 0);
    }

    void neq(int x, int y) {
        either(x, 0, y, 0);
        either(x, 1, y, 1);
    }

    bool satisfiable() {
        SCC s(g);
        for (int i = 1; i <= n; ++i) {
            int t = s.bel[2 * i - 1], f = s.bel[2 * i];
            if (t == f) {
                return false;
            }
            assignment[i] = t < f;
        }
        return true;
    }
};
