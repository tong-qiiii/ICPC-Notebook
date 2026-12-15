#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
#define ll long long
#endif

struct DSUOnTree
{
    int n = 0, diff = 0;
    vector<vector<int>> g;
    vector<int> color, siz, son, ans;
    DSUOnTree(int n = 0)
    {
        init(n);
    }

    void init(int n_)
    {
        n = n_;
        g.assign(n + 1, {});
        color.assign(n + 1, 0);
        siz.assign(n + 1, 0);
        son.assign(n + 1, 0);
        ans.assign(n + 1, 0);
        col.assign(n + 1, 0);
        cnt.clear();
        diff = 0;
    }

    void add(int u, int v)
    {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    void set_color(int u, int c)
    {
        color[u] = c;
    }

    const vector<int> &work(int root = 1)
    {
        if (!n)
        {
            return ans;
        }
        vector<int> xs(color.begin() + 1, color.end());
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        for (int u = 1; u <= n; ++u)
        {
            col[u] = lower_bound(xs.begin(), xs.end(), color[u]) - xs.begin();
        }
        cnt.assign(xs.size(), 0);
        fill(son.begin(), son.end(), 0);
        fill(ans.begin(), ans.end(), 0);
        diff = 0;
        id.assign(1, 0);
        dfn.resize(n + 1);
        dfs_size(root, 0);
        dfs(root, 0, false);
        return ans;
    }

  private:
    vector<int> col, cnt, id, dfn;
    void dfs_size(int u, int p)
    {
        dfn[u] = id.size();
        id.push_back(u);
        siz[u] = 1;
        for (int v : g[u])
        {
            if (v == p)
            {
                continue;
            }
            dfs_size(v, u);
            siz[u] += siz[v];
            if (siz[v] > siz[son[u]])
            {
                son[u] = v;
            }
        }
    }

    void calc(int u, int k)
    {
        for (int i = dfn[u]; i < dfn[u] + siz[u]; ++i)
        {
            change(id[i], k);
        }
    }

    void change(int u, int k)
    {
        int &c = cnt[col[u]];
        diff -= c > 0;
        c += k;
        diff += c > 0;
    }

    void dfs(int u, int p, bool keep)
    {
        for (int v : g[u])
        {
            if (v == p || v == son[u])
            {
                continue;
            }
            dfs(v, u, false);
        }
        if (son[u])
        {
            dfs(son[u], u, true);
        }
        for (int v : g[u])
        {
            if (v == p || v == son[u])
            {
                continue;
            }
            calc(v, 1);
        }
        change(u, 1);
        ans[u] = diff;
        if (!keep)
        {
            calc(u, -1);
        }
    }
};
