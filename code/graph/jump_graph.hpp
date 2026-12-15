#pragma once
#include <cassert>
#include <bits/stdc++.h>
using namespace std;

// 长度 2^k 的祖先链共用一对出入点，单点直接用原编号。
struct JumpGraph
{
    int n, LOG, tot;
    vector<vector<int>> tree, g, fa, id;
    vector<int> dep, indeg;

    JumpGraph(int n = 0)
    {
        init(n);
    }

    void init(int m)
    {
        n = tot = m;
        tree.assign(n + 1, {});
        g.clear();
        fa.clear();
        id.clear();
        dep.clear();
        indeg.clear();
    }

    void add_tree(int u, int v)
    {
        tree[u].push_back(v);
        tree[v].push_back(u);
    }

    void p2p(int u, int v)
    {
        g[u].push_back(v);
        ++indeg[v];
    }

    int in(int u) const
    {
        return u + (u > n);
    }

    void build(int root = 1)
    {
        assert(1 <= root && root <= n);
        dep.assign(n + 1, 0);
        vector<int> q{0, root}, p(n + 1);
        dep[root] = 1;
        for (int i = 1; i <= n; ++i)
        {
            int u = q[i];
            for (int v : tree[u])
            {
                if (v != p[u])
                {
                    p[v] = u;
                    dep[v] = dep[u] + 1;
                    q.push_back(v);
                }
            }
        }

        // 按实际树高分层，只有能完整覆盖的块才分配节点。
        LOG = 1;
        while ((1LL << LOG) <= dep[q.back()])
        {
            ++LOG;
        }
        fa.assign(LOG, vector<int>(n + 1));
        id = fa;
        fa[0].swap(p);
        iota(id[0].begin(), id[0].end(), 0);
        tot = n;
        for (int k = 1; k < LOG; ++k)
        {
            for (int u = 1; u <= n; ++u)
            {
                int v = fa[k - 1][u];
                fa[k][u] = fa[k - 1][v];
                if (dep[u] >= (1 << k))
                {
                    id[k][u] = tot + 1;
                    tot += 2;
                }
            }
        }
        g.assign(tot + 1, {});
        indeg.assign(tot + 1, 0);
        for (int k = 1; k < LOG; ++k)
        {
            for (int u = 1; u <= n; ++u)
            {
                int a = id[k][u];
                if (a)
                {
                    for (int v : {u, fa[k - 1][u]})
                    {
                        int b = id[k - 1][v];
                        p2p(a, b);
                        p2p(in(b), in(a));
                    }
                }
            }
        }
    }

    int kth(int u, int k) const
    {
        if (k < 0 || k >= dep[u])
        {
            return 0;
        }
        for (int i = 0; k; ++i, k >>= 1)
        {
            if (k & 1)
            {
                u = fa[i][u];
            }
        }
        return u;
    }

    int lca(int u, int v) const
    {
        if (dep[u] < dep[v])
        {
            swap(u, v);
        }
        u = kth(u, dep[u] - dep[v]);
        if (u == v)
        {
            return u;
        }
        for (int k = LOG - 1; k >= 0; --k)
        {
            if (fa[k][u] != fa[k][v])
            {
                u = fa[k][u];
                v = fa[k][v];
            }
        }
        return fa[0][u];
    }

    int next_on_path(int u, int v) const
    {
        if (lca(u, v) != u)
        {
            return fa[0][u];
        }
        return kth(v, dep[v] - dep[u] - 1);
    }

    void link(int s, int u, int v, bool rev)
    {
        int p = lca(u, v);
        auto cover = [&](int u, int len)
        {
            if (!len)
            {
                return;
            }
            int k = 0;
            while ((1LL << (k + 1)) <= len)
            {
                ++k;
            }
            auto add = [&](int a)
            {
                if (rev)
                {
                    p2p(in(a), s);
                }
                else
                {
                    p2p(s, a);
                }
            };
            // 两端各取最长的二次幂块。重叠只会重复依赖。
            add(id[k][u]);
            if (len > (1 << k))
            {
                add(id[k][kth(u, len - (1 << k))]);
            }
        };
        cover(u, dep[u] - dep[p] + 1);
        cover(v, dep[v] - dep[p]);
    }

    void p2path(int s, int u, int v)
    {
        link(s, u, v, false);
    }

    void path2p(int u, int v, int t)
    {
        link(t, u, v, true);
    }

    vector<int> topo() const
    {
        vector<int> d = indeg, ans;
        queue<int> q;
        for (int u = 1; u <= tot; ++u)
        {
            if (!d[u])
            {
                q.push(u);
            }
        }
        int cnt = 0;
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            ++cnt;
            if (u <= n)
            {
                ans.push_back(u);
            }
            for (int v : g[u])
            {
                if (!--d[v])
                {
                    q.push(v);
                }
            }
        }
        if (cnt != tot)
        {
            return {};
        }
        return ans;
    }
};
