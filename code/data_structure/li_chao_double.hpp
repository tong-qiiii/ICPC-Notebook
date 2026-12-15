#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
#define ll long long
#endif

struct LiChaoD
{
    static constexpr double NEG_INF = -std::numeric_limits<double>::infinity();

    struct Line
    {
        double k = 0;
        double b = NEG_INF;

        double eval(ll x) const
        {
            return k * x + b;
        }
    };

    struct Node
    {
        int lc = 0;
        int rc = 0;
        Line line;
        bool has = false;
    };

    ll L = 0, R = -1;
    std::vector<Node> tr;

    LiChaoD() = default;

    LiChaoD(ll l, ll r)
    {
        init(l, r);
    }

    void init(ll l, ll r)
    {
        L = l;
        R = r;
        tr.assign(2, Node{});
    }

    void add_line(double k, double b)
    {
        insert_line(1, L, R, Line{k, b});
    }

    void add_seg(double k, double b, ll ql, ll qr)
    {
        ql = std::max(ql, L);
        qr = std::min(qr, R);
        if (ql > qr)
        {
            return;
        }

        insert_seg(1, L, R, ql, qr, Line{k, b});
    }

    double query(ll x) const
    {
        return query_impl(1, L, R, x);
    }

  private:
    static ll midpoint(ll l, ll r)
    {
        return l + (ll)(((__int128_t)r - l) / 2);
    }

    int new_node()
    {
        tr.push_back(Node{});
        return (int)tr.size() - 1;
    }

    void insert_line(int p, ll l, ll r, Line line)
    {
        if (!tr[p].has)
        {
            tr[p].line = line;
            tr[p].has = true;
            return;
        }
        ll mid = midpoint(l, r);
        Line &best = tr[p].line;
        if (line.eval(mid) > best.eval(mid))
        {
            swap(line, best);
        }
        // 直线差是一次函数，两端都不优就不再开点。
        if (line.eval(l) > best.eval(l))
        {
            insert_line(child(p, false), l, mid, line);
        }
        else if (line.eval(r) > best.eval(r))
        {
            insert_line(child(p, true), mid + 1, r, line);
        }
    }

    int child(int p, bool right)
    {
        if (right)
        {
            if (!tr[p].rc)
            {
                tr[p].rc = new_node();
            }
            return tr[p].rc;
        }
        if (!tr[p].lc)
        {
            tr[p].lc = new_node();
        }
        return tr[p].lc;
    }

    void insert_seg(int p, ll l, ll r, ll ql, ll qr, Line line)
    {
        if (ql <= l && r <= qr)
        {
            insert_line(p, l, r, line);
            return;
        }

        ll mid = midpoint(l, r);

        if (ql <= mid)
        {
            insert_seg(child(p, false), l, mid, ql, qr, line);
        }

        if (qr > mid)
        {
            insert_seg(child(p, true), mid + 1, r, ql, qr, line);
        }
    }

    double query_impl(int p, ll l, ll r, ll x) const
    {
        if (!p)
        {
            return NEG_INF;
        }

        double res = tr[p].line.eval(x);

        if (l == r)
        {
            return res;
        }

        ll mid = midpoint(l, r);

        if (x <= mid)
        {
            return std::max(res, query_impl(tr[p].lc, l, mid, x));
        }

        return std::max(res, query_impl(tr[p].rc, mid + 1, r, x));
    }
};
