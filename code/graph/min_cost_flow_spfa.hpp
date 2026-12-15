#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
#define ll long long
#endif
#ifndef pll
#define pll pair<long long, long long>
#endif

struct MCMF
{
    struct Edge
    {
        int to, rev;
        ll cap, cost;
    };

    int n;
    vector<vector<Edge>> g;
    vector<ll> dis;
    // pre[v] 是 v 的邻接表中指回前驱的反向边编号。
    vector<int> pre;
    vector<char> in;

    MCMF(int n = 0)
    {
        init(n);
    }

    void init(int n_)
    {
        n = n_;
        g.assign(n + 1, {});
        dis.resize(n + 1);
        pre.resize(n + 1);
        in.resize(n + 1);
    }

    void add(int u, int v, ll cap, ll cost)
    {
        int iu = g[u].size();
        int iv = g[v].size();

        if (u == v)
        {
            ++iv;
        }

        g[u].push_back({v, iv, cap, cost});
        g[v].push_back({u, iu, 0, -cost});
    }

    bool spfa(int s, int t)
    {
        const ll INF = 1LL << 60;

        fill(dis.begin(), dis.end(), INF);
        fill(in.begin(), in.end(), false);

        queue<int> q;
        dis[s] = 0;
        in[s] = true;
        q.push(s);

        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            in[u] = false;

            for (const Edge &e : g[u])
            {
                if (e.cap > 0 && dis[e.to] > dis[u] + e.cost)
                {
                    dis[e.to] = dis[u] + e.cost;
                    pre[e.to] = e.rev;

                    if (!in[e.to])
                    {
                        in[e.to] = true;
                        q.push(e.to);
                    }
                }
            }
        }

        return dis[t] != INF;
    }

    pll flow(int s, int t, ll lim = numeric_limits<ll>::max())
    {
        if (s == t)
        {
            return {0, 0};
        }

        ll maxflow = 0;
        ll mincost = 0;

        while (maxflow < lim && spfa(s, t))
        {
            ll f = lim - maxflow;

            for (int v = t; v != s;)
            {
                const Edge &e = g[v][pre[v]];
                f = min(f, g[e.to][e.rev].cap);
                v = e.to;
            }
            for (int v = t; v != s;)
            {
                Edge &e = g[v][pre[v]];
                e.cap += f;
                g[e.to][e.rev].cap -= f;
                v = e.to;
            }

            maxflow += f;
            mincost += f * dis[t];
        }

        return {maxflow, mincost};
    }
};
