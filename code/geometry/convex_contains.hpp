#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
#define ll long long
#endif

#include "polygon.hpp"
#include "convex_hull.hpp"
inline PointInPolygon point_in_convex_polygon(const vector<PointI> &p, PointI q)
{
    int n = (int)p.size();

    if (n == 0)
    {
        return PointInPolygon::OUT;
    }

    if (n == 1)
    {
        if (q == p[0])
        {
            return PointInPolygon::ON;
        }
        return PointInPolygon::OUT;
    }

    if (n == 2)
    {
        if (on_segment(q, SegmentI{p[0], p[1]}))
        {
            return PointInPolygon::ON;
        }
        return PointInPolygon::OUT;
    }

    // 若起点位于边中间，或所有点共线，改用逐边判定。
    if (orient(p[0], p[1], p.back()) == 0)
    {
        return point_in_polygon(p, q);
    }

    // 找首射线上离 p[0] 最远的边界点
    int lo = 1, hi = n - 1;

    while (lo < hi)
    {
        int mid = (lo + hi + 1) / 2;

        if (orient(p[0], p[1], p[mid]) == 0)
        {
            lo = mid;
        }
        else
        {
            hi = mid - 1;
        }
    }

    int L = lo;

    // 找尾射线上离 p[0] 最远的边界点
    lo = 1;
    hi = n - 1;

    while (lo < hi)
    {
        int mid = (lo + hi) / 2;

        if (orient(p[0], p[n - 1], p[mid]) == 0)
        {
            hi = mid;
        }
        else
        {
            lo = mid + 1;
        }
    }

    int R = lo;

    int a = orient(p[0], p[L], q);
    int b = orient(p[0], p[R], q);

    if (a < 0 || b > 0)
    {
        return PointInPolygon::OUT;
    }

    if (a == 0)
    {
        if (on_segment(q, SegmentI{p[0], p[L]}))
        {
            return PointInPolygon::ON;
        }
        return PointInPolygon::OUT;
    }

    if (b == 0)
    {
        if (on_segment(q, SegmentI{p[0], p[R]}))
        {
            return PointInPolygon::ON;
        }
        return PointInPolygon::OUT;
    }

    int l = L, r = R;

    while (r - l > 1)
    {
        int mid = (l + r) / 2;

        if (orient(p[0], p[mid], q) >= 0)
        {
            l = mid;
        }
        else
        {
            r = mid;
        }
    }

    int o = orient(p[l], p[l + 1], q);

    if (o < 0)
    {
        return PointInPolygon::OUT;
    }

    if (o == 0)
    {
        if (on_segment(q, SegmentI{p[l], p[l + 1]}))
        {
            return PointInPolygon::ON;
        }
        return PointInPolygon::OUT;
    }

    return PointInPolygon::IN;
}
