#pragma once
#include "convex_contains.hpp"

// 输入为逆时针凸包，可保留边上的共线点，不重复首点。
struct ConvexQuery
{
    vector<PointI> p;

    ConvexQuery(const vector<PointI> &a)
    {
        int n = a.size();
        for (int i = 0; i < n; ++i)
        {
            if (orient(a[(i + n - 1) % n], a[i], a[(i + 1) % n]) != 0)
            {
                p.push_back(a[i]);
            }
        }
        if (p.empty() && n)
        {
            auto [l, r] = minmax_element(a.begin(), a.end());
            p.push_back(*l);
            if (*l != *r)
            {
                p.push_back(*r);
            }
        }
    }
    PointInPolygon query(PointI q) const
    {
        return point_in_convex_polygon(p, q);
    }
};
