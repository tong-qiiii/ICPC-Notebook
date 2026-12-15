#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
#define ll long long
#endif

struct LCT
{
    int n = 0;
    vector<array<int, 2>> ch;
    vector<int> fa, siz, stk;
    vector<ll> val, sum, add;
    vector<char> rev;
    LCT(int n = 0)
    {
        init(n);
    }

    void init(int n_)
    {
        n = n_;
        ch.assign(n + 1, {0, 0});
        fa.assign(n + 1, 0);
        siz.assign(n + 1, 1);
        stk.assign(n + 1, 0);
        val.assign(n + 1, 0);
        sum.assign(n + 1, 0);
        add.assign(n + 1, 0);
        rev.assign(n + 1, 0);
        siz[0] = 0;
    }

    void makeroot(int u)
    {
        access(u);
        apply_rev(u);
    }

    int findroot(int u)
    {
        access(u);
        push_down(u);
        while (ch[u][0])
        {
            u = ch[u][0];
            push_down(u);
        }
        splay(u);
        return u;
    }

    bool connected(int u, int v)
    {
        if (u == v)
        {
            return true;
        }
        return findroot(u) == findroot(v);
    }

    void split(int u, int v)
    {
        makeroot(u);
        access(v);
    }

    bool link(int u, int v)
    {
        makeroot(u);
        if (findroot(v) == u)
        {
            return false;
        }
        fa[u] = v;
        return true;
    }

    bool cut(int u, int v)
    {
        split(u, v);
        if (ch[v][0] != u || ch[u][1])
        {
            return false;
        }
        ch[v][0] = 0;
        fa[u] = 0;
        push_up(v);
        return true;
    }

    void set_val(int u, ll w)
    {
        access(u);
        val[u] = w;
        push_up(u);
    }

    void path_add(int u, int v, ll w)
    {
        split(u, v);
        apply_add(v, w);
    }

    ll path_sum(int u, int v)
    {
        split(u, v);
        return sum[v];
    }

  private:
    bool is_root(int u) const
    {
        int f = fa[u];
        return ch[f][0] != u && ch[f][1] != u;
    }

    void push_up(int u)
    {
        siz[u] = siz[ch[u][0]] + siz[ch[u][1]] + 1;
        sum[u] = sum[ch[u][0]] + sum[ch[u][1]] + val[u];
    }

    void apply_rev(int u)
    {
        if (!u)
        {
            return;
        }
        swap(ch[u][0], ch[u][1]);
        rev[u] ^= 1;
    }

    void apply_add(int u, ll v)
    {
        if (!u)
        {
            return;
        }
        val[u] += v;
        sum[u] += v * siz[u];
        add[u] += v;
    }

    void push_down(int u)
    {
        if (rev[u])
        {
            apply_rev(ch[u][0]);
            apply_rev(ch[u][1]);
            rev[u] = 0;
        }
        if (add[u])
        {
            apply_add(ch[u][0], add[u]);
            apply_add(ch[u][1], add[u]);
            add[u] = 0;
        }
    }

    void rotate(int u)
    {
        int v = fa[u];
        int z = fa[v];
        int k = (ch[v][1] == u);
        int w = ch[u][k ^ 1];
        if (!is_root(v))
        {
            ch[z][ch[z][1] == v] = u;
        }
        fa[u] = z;
        ch[u][k ^ 1] = v;
        fa[v] = u;
        ch[v][k] = w;
        if (w)
        {
            fa[w] = v;
        }
        push_up(v);
        push_up(u);
    }

    void splay(int u)
    {
        int top = 0;
        int v = u;
        stk[++top] = v;
        while (!is_root(v))
        {
            v = fa[v];
            stk[++top] = v;
        }
        while (top)
        {
            push_down(stk[top--]);
        }
        while (!is_root(u))
        {
            int v = fa[u];
            int z = fa[v];
            if (!is_root(v))
            {
                if ((ch[v][1] == u) == (ch[z][1] == v))
                {
                    rotate(v);
                }
                else
                {
                    rotate(u);
                }
            }
            rotate(u);
        }
    }

    // 每次接上上一个辅助树，最后统一把原点伸展到根。
    void access(int u)
    {
        int v = 0;
        for (int p = u; p; p = fa[p])
        {
            splay(p);
            ch[p][1] = v;
            push_up(p);
            v = p;
        }
        splay(u);
    }
};
