#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
#define ll long long
#endif

#include "scc.hpp"
struct TwoSAT
{
    int n;
    SCC scc;
    vector<int> assignment;
    TwoSAT(int n = 0)
    {
        init(n);
    }

    void init(int n_)
    {
        n = n_;
        scc.init(2 * n);
        assignment.assign(n + 1, 0);
    }

    int id(int x, bool v) const

    {
        return 2 * x - v;
    }

    int opp(int u) const

    {
        return ((u - 1) ^ 1) + 1;
    }

    void either(int x, bool vx, int y, bool vy)
    {
        int a = id(x, vx);
        int b = id(y, vy);

        scc.add(opp(a), b);
        scc.add(opp(b), a);
    }

    void force(int x, bool v)
    {
        either(x, v, x, v);
    }

    void eq(int x, int y)
    {
        either(x, true, y, false);
        either(x, false, y, true);
    }

    void neq(int x, int y)
    {
        either(x, true, y, true);
        either(x, false, y, false);
    }

    bool satisfiable()
    {
        scc.work();
        const auto &bel = scc.bel;

        for (int x = 1; x <= n; ++x)
        {
            int f = id(x, false);
            int t = id(x, true);

            if (bel[f] == bel[t])
            {
                return false;
            }

            assignment[x] = bel[t] < bel[f];
        }

        return true;
    }
};
