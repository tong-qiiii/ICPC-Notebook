#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
#define ll long long
#endif

struct PSTColor
{
    struct Node
    {
        int lc = 0;
        int rc = 0;
        int sum = 0;
    };

    int n = 0;
    vector<Node> tr;
    vector<int> root;

    PSTColor()
    {
        init();
    }

    void init()
    {
        n = 0;
        tr.assign(1, {});
        root.clear();
    }

    int clone(int p)
    {
        tr.push_back(tr[p]);
        return (int)tr.size() - 1;
    }

    int modify(int pre, int l, int r, int pos, int v)
    {
        int cur = clone(pre);
        tr[cur].sum += v;

        if (l == r)
        {
            return cur;
        }

        int mid = (l + r) >> 1;

        if (pos <= mid)
        {
            tr[cur].lc = modify(tr[pre].lc, l, mid, pos, v);
        }
        else
        {
            tr[cur].rc = modify(tr[pre].rc, mid + 1, r, pos, v);
        }

        return cur;
    }

    // 当前版本中，统计前驱位置小于 L 的前缀元素个数。
    int prefix(int p, int l, int r, int L) const
    {
        if (!p || r <= L)
        {
            return tr[p].sum;
        }
        int mid = (l + r) / 2;
        if (L <= mid)
        {
            return prefix(tr[p].lc, l, mid, L);
        }
        return tr[tr[p].lc].sum + prefix(tr[p].rc, mid + 1, r, L);
    }

    void build(const vector<int> &a)
    {
        init();

        n = (int)a.size() - 1;
        root.assign(n + 1, 0);

        vector<int> b(a.begin() + 1, a.end());
        sort(b.begin(), b.end());
        b.erase(unique(b.begin(), b.end()), b.end());

        vector<int> last(b.size() + 1);

        for (int i = 1; i <= n; i++)
        {
            int c = lower_bound(b.begin(), b.end(), a[i]) - b.begin() + 1;

            // pre[i]+1 在 [1,n] 中，每个前缀只复制一条路径。
            root[i] = modify(root[i - 1], 1, n, last[c] + 1, 1);

            last[c] = i;
        }
    }

    int query(int l, int r) const
    {
        // 位置 1..l-1 的前驱一定也小于 l。
        return prefix(root[r], 1, n, l) - (l - 1);
    }
};
