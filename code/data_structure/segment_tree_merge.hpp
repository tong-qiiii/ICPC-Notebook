#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
#define ll long long
#endif

struct SegMerge
{
    struct Node
    {
        int lc = 0;
        int rc = 0;
        ll mx = 0;
        int pos = 0;
    };

    int V = 0;
    std::vector<Node> tr;
    std::vector<int> root;

    SegMerge() = default;

    SegMerge(int n, int V)
    {
        init(n, V);
    }

    void init(int n, int V_)
    {
        V = V_;
        tr.assign(1, Node{});
        root.assign(n + 1, 0);
    }

    void add(int id, int pos, ll delta)
    {
        root[id] = add_impl(root[id], 1, V, pos, delta);
    }

    int merge(int x, int y)
    {
        return merge_impl(x, y, 1, V);
    }

    // 从 p 中取出闭区间，返回两个互不共享节点的根。
    pair<int, int> split(int p, int L, int R)
    {
        return cut(p, 1, V, L, R);
    }

  private:
    pair<int, int> cut(int p, int l, int r, int L, int R)
    {
        if (!p || L > R || R < l || r < L)
        {
            return {p, 0};
        }
        if (L <= l && r <= R)
        {
            return {0, p};
        }
        int mid = l + (r - l) / 2;
        auto [a, b] = cut(tr[p].lc, l, mid, L, R);
        auto [c, d] = cut(tr[p].rc, mid + 1, r, L, R);
        if (!b && !d)
        {
            return {p, 0};
        }
        if (!a && !c)
        {
            return {0, p};
        }
        int q = new_node();
        tr[p].lc = a;
        tr[p].rc = c;
        tr[q].lc = b;
        tr[q].rc = d;
        pull(p);
        pull(q);
        return {p, q};
    }

    int new_node()
    {
        tr.push_back(Node{});
        return (int)tr.size() - 1;
    }

    void pull(int p)
    {
        int l = tr[p].lc;
        int r = tr[p].rc;

        int u = l;
        if (!l || (r && tr[r].mx > tr[l].mx))
        {
            u = r;
        }
        tr[p].mx = tr[u].mx;
        tr[p].pos = tr[u].pos;
    }

    int add_impl(int p, int l, int r, int pos, ll delta)
    {
        if (!p)
        {
            p = new_node();
        }

        if (l == r)
        {
            tr[p].mx += delta;
            tr[p].pos = 0;
            if (tr[p].mx)
            {
                tr[p].pos = l;
            }
            return p;
        }

        int mid = l + (r - l) / 2;

        if (pos <= mid)
        {
            tr[p].lc = add_impl(tr[p].lc, l, mid, pos, delta);
        }
        else
        {
            tr[p].rc = add_impl(tr[p].rc, mid + 1, r, pos, delta);
        }

        pull(p);
        return p;
    }

    int merge_impl(int x, int y, int l, int r)
    {
        if (!x || !y)
        {
            return x | y;
        }

        if (l == r)
        {
            tr[x].mx += tr[y].mx;
            tr[x].pos = 0;
            if (tr[x].mx)
            {
                tr[x].pos = l;
            }
            return x;
        }

        int mid = l + (r - l) / 2;

        tr[x].lc = merge_impl(tr[x].lc, tr[y].lc, l, mid);
        tr[x].rc = merge_impl(tr[x].rc, tr[y].rc, mid + 1, r);

        pull(x);
        return x;
    }
};
