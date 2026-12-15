#include "code/geometry/convex_contains_variant.hpp"
int main()
{
    mt19937 gen(20261016);
    auto h = convex_hull(vector<PointI>{{0, 0}, {4, 0}, {4, 4}, {0, 4}});
    assert(point_in_convex_polygon(h, {2, 2}) == PointInPolygon::IN);
    {
        for (int t = 0; t < 500; t++)
        {
            vector<PointI> p;
            for (int i = gen() % 30; i; i--)
            {
                p.push_back({int(gen() % 21) - 10, int(gen() % 21) - 10});
            }
            for (bool keep : {false, true})
            {
                auto h = convex_hull(p, keep);
                for (int q = 0; q < 100; q++)
                {
                    PointI x{int(gen() % 25) - 12, int(gen() % 25) - 12};
                    assert(point_in_convex_polygon(h, x) ==
                           point_in_polygon(h, x));
                }
            }
        }
    }

    vector<PointI> a{{1, 0}, {2, 0}, {2, 2}, {0, 2}, {0, 0}};
    for (int i = 0; i < 5; ++i)
    {
        ConvexQuery cq(a);
        for (int u = -1; u <= 3; ++u)
        {
            for (int v = -1; v <= 3; ++v)
            {
                PointI p{u, v};
                auto ans = point_in_polygon(a, p);
                assert(cq.query(p) == ans);
                assert(point_in_convex_polygon(a, p) == ans);
            }
        }
        rotate(a.begin(), a.begin() + 1, a.end());
    }
    assert(ConvexQuery({}).query({0, 0}) == PointInPolygon::OUT);
    assert(ConvexQuery({{1, 0}, {2, 0}, {0, 0}}).query({2, 0}) == PointInPolygon::ON);
    cout << "PASS convex_contains_variant\n";
}
