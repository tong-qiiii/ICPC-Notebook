#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
#define ll long long
#endif

#include "geometry_base.hpp"
inline vector<PointI> convex_hull(vector<PointI> p, bool keep_collinear = false)
{
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());

    int n = (int)p.size();
    if (n <= 2)
    {
        return p;
    }

    bool all_collinear = true;

    for (int i = 2; i < n; ++i)
    {
        if (orient(p[0], p[1], p[i]) != 0)
        {
            all_collinear = false;
            break;
        }
    }

    if (all_collinear)
    {
        if (keep_collinear)
        {
            return p;
        }

        return {p.front(), p.back()};
    }

    vector<PointI> lo;
    auto sweep = [&]()
    {
        int start = lo.size();
        for (PointI u : p)
        {
            while ((int)lo.size() >= start + 2)
            {
                int k = lo.size();
                int d = orient(lo[k - 2], lo[k - 1], u);
                if (d > 0 || (keep_collinear && d == 0))
                {
                    break;
                }
                lo.pop_back();
            }
            lo.push_back(u);
        }
        lo.pop_back();
    };
    sweep();
    reverse(p.begin(), p.end());
    sweep();

    return lo;
}
