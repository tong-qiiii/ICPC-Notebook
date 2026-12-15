#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
#define ll long long
#endif

struct PDSU
{
    struct Node
    {
        int l = 0, r = 0;
        // 未建点默认是秩为 0 的根，负数记录根的秩。
        int val = 0;
    };

    int n, base;
    vector<Node> tr;

    PDSU(int n = 0)
    {
        init(n);
    }

    void init(int n_)
    {
        n = n_;

        tr.assign(1, {});
        base = 0;
    }

    int get(int u, int l, int r, int pos) const
    {
        if (!u || l == r)
        {
            return tr[u].val;
        }
        int mid = (l + r) / 2;
        if (pos <= mid)
        {
            return get(tr[u].l, l, mid, pos);
        }
        return get(tr[u].r, mid + 1, r, pos);
    }

    int modify(int pre, int l, int r, int pos, int v)
    {
        int u = tr.size();
        tr.push_back(tr[pre]);
        if (l == r)
        {
            tr[u].val = v;
            return u;
        }
        int mid = (l + r) / 2;
        if (pos <= mid)
        {
            tr[u].l = modify(tr[pre].l, l, mid, pos, v);
        }
        else
        {
            tr[u].r = modify(tr[pre].r, mid + 1, r, pos, v);
        }
        return u;
    }

    pair<int, int> locate(int root, int u) const
    {
        int v = get(root, 1, n, u);
        while (v > 0)
        {
            u = v;
            v = get(root, 1, n, u);
        }
        return {u, -v};
    }
    int find(int root, int u) const
    {
        return locate(root, u).first;
    }
    int merge(int root, int u, int v)
    {
        auto [a, ra] = locate(root, u);
        auto [b, rb] = locate(root, v);
        if (a == b)
        {
            return root;
        }
        if (ra > rb)
        {
            swap(a, b);
        }
        root = modify(root, 1, n, a, b);
        if (ra == rb)
        {
            root = modify(root, 1, n, b, -rb - 1);
        }
        return root;
    }
    bool same(int root, int u, int v) const
    {
        return find(root, u) == find(root, v);
    }
};
