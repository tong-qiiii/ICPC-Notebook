#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
#define ll long long
#endif

struct Query
{
    int l, r, id, extra;
};

template <class Add, class Del>
vector<ll> mo_tree(const vector<vector<int>> &g, const vector<pair<int, int>> &paths, ll &now,
                   Add add_node, Del del_node)
{
    int n = (int)g.size() - 1;
    int m = (int)paths.size();
    if (!n)
    {
        return {};
    }
    vector<int> fa(n + 1), up(n + 1), dep(n + 1);
    vector<int> in(n + 1), out(n + 1);
    vector<int> euler(2 * n + 1);

    int timer = 0;

    auto dfs = [&](auto &&self, int u, int f) -> void
    {
        dep[u] = dep[f] + 1;

        fa[u] = up[u] = f;
        int a = up[f], b = up[a];
        if (2 * dep[a] == dep[f] + dep[b])
        {
            up[u] = b;
        }

        in[u] = ++timer;
        euler[timer] = u;

        for (int v : g[u])
        {
            if (v == f)
            {
                continue;
            }

            self(self, v, u);
        }

        out[u] = ++timer;
        euler[timer] = u;
    };

    dfs(dfs, 1, 0);

    // 调用前已经按入栈时间排好序。
    auto lca = [&](int u, int v)
    {
        while (in[v] > in[u])
        {
            while (in[up[v]] > in[u])
            {
                v = up[v];
            }
            v = fa[v];
        }
        return v;
    };
    vector<Query> q(m);

    for (int id = 0; id < m; ++id)
    {
        int u, v;
        tie(u, v) = paths[id];

        if (in[u] > in[v])
        {
            swap(u, v);
        }

        int p = lca(u, v);

        if (p == u)
        {
            q[id] = {in[u], in[v], id, 0};
        }
        else
        {
            q[id] = {out[u], in[v], id, p};
        }
    }

    int len = 2 * n;
    int B = max(1, len / max(1, (int)sqrt(m)));

    sort(q.begin(), q.end(),
         [&](const Query &A, const Query &B_)
         {
             int ba = (A.l - 1) / B, bb = (B_.l - 1) / B;
             if (ba != bb)
             {
                 return ba < bb;
             }
             if (ba & 1)
             {
                 return A.r > B_.r;
             }
             return A.r < B_.r;
         });

    vector<int> vis(n + 1);

    auto flip = [&](int pos)
    {
        int u = euler[pos];

        if (vis[u])
        {
            del_node(u);
        }
        else
        {
            add_node(u);
        }

        vis[u] ^= 1;
    };

    vector<ll> ans(m);

    int L = 1, R = 0;

    for (auto [l, r, id, extra] : q)
    {
        while (L > l)
        {
            flip(--L);
        }
        while (R < r)
        {
            flip(++R);
        }
        while (L < l)
        {
            flip(L++);
        }
        while (R > r)
        {
            flip(R--);
        }

        if (extra)
        {
            add_node(extra);
        }
        ans[id] = now;
        if (extra)
        {
            del_node(extra);
        }
    }

    return ans;
}
