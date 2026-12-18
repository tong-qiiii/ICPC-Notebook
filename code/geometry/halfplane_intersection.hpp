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

struct HalfPlaneIntersection {
    using P = complex<long double>;
    using L = pair<P, P>;

    long double eps;
    vector<L> h;

    HalfPlaneIntersection(long double eps = 1e-9L) : eps(eps), h(1) {}

    long double cross(P a, P b) {
        return imag(conj(a) * b);
    }

    void add(P a, P b) {
        P v = (b - a) / abs(b - a);
        h.push_back({a, v});
    }

    bool outside(L a, P p) {
        return cross(a.second, p - a.first) < -eps;
    }

    P intersect(L a, L b) {
        return a.first + a.second * (cross(b.first - a.first, b.second)
            / cross(a.second, b.second));
    }

    long double angle(P v) {
        long double a = arg(v);
        if (a < 0) {
            a += 2 * acosl(-1.0L);
        }
        return a;
    }

    vector<P> work() {
        vector<L> a = h, q(h.size() + 1);
        sort(a.begin() + 1, a.end(), [&](L x, L y) {
            return angle(x.second) < angle(y.second);
        });
        int l = 1, r = 0;
        for (int i = 1; i < (int)a.size(); i++) {
            if (l <= r && abs(cross(q[r].second, a[i].second)) <= eps
                && real(conj(q[r].second) * a[i].second) > 0) {
                if (!outside(a[i], q[r].first)) {
                    continue;
                }
                r--;
            }
            while (l < r && outside(a[i], intersect(q[r - 1], q[r]))) {
                r--;
            }
            while (l < r && outside(a[i], intersect(q[l], q[l + 1]))) {
                l++;
            }
            if (l <= r && abs(cross(q[r].second, a[i].second)) <= eps) {
                return vector<P>(1);
            }
            q[++r] = a[i];
        }
        while (l < r && outside(q[l], intersect(q[r - 1], q[r]))) {
            r--;
        }
        while (l < r && outside(q[r], intersect(q[l], q[l + 1]))) {
            l++;
        }
        if (r - l + 1 < 3) {
            return vector<P>(1);
        }
        q[r + 1] = q[l];
        vector<P> p(1);
        for (int i = l; i <= r; i++) {
            P v = intersect(q[i], q[i + 1]);
            if (p.size() == 1 || abs(p.back() - v) > eps) {
                p.push_back(v);
            }
        }
        if (p.size() > 2 && abs(p.back() - p[1]) <= eps) {
            p.pop_back();
        }
        long double area = 0;
        for (int i = 2; i + 1 < (int)p.size(); i++) {
            area += cross(p[i] - p[1], p[i + 1] - p[1]);
        }
        if (area <= eps) {
            return vector<P>(1);
        }
        return p;
    }
};
