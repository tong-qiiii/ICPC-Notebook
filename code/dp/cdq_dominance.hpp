#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
#define ll long long
#endif

inline constexpr ll NEG = LLONG_MIN;

// true : 严格 <
// false: 允许 <=

struct Node
{
    ll x, y, z;
    ll w, dp;
    int id, rz;
};

struct BIT
{
    int n;
    vector<ll> t;
    vector<int> touched;

    void init(int n_)
    {
        n = n_;
        t.assign(n + 1, NEG);
        touched.clear();
    }

    void modify(int x, ll v)
    {
        for (; x <= n; x += x & -x)
        {
            if (t[x] == NEG)
            {
                touched.push_back(x);
            }
            t[x] = max(t[x], v);
        }
    }

    ll query(int x)
    {
        ll res = NEG;
        for (; x > 0; x -= x & -x)
        {
            res = max(res, t[x]);
        }
        return res;
    }

    void clear()
    {
        for (int x : touched)
        {
            t[x] = NEG;
        }
        touched.clear();
    }
};

template <bool STRICT_X = true, bool STRICT_Y = true, bool STRICT_Z = true>
struct CDQDominance
{
    int n;
    vector<Node> a;
    BIT bit;

    void trans(int l, int mid, int r)
    {
        vector<int> L(mid - l + 1), R(r - mid);
        iota(L.begin(), L.end(), l);
        iota(R.begin(), R.end(), mid + 1);
        auto cmp = [&](int i, int j)
        {
            return a[i].y < a[j].y;
        };
        sort(L.begin(), L.end(), cmp);
        sort(R.begin(), R.end(), cmp);

        int p = 0;

        for (int v : R)
        {
            while (p < (int)L.size())
            {
                int u = L[p];
                if (a[u].y > a[v].y || (STRICT_Y && a[u].y == a[v].y))
                {
                    break;
                }
                bit.modify(a[u].rz, a[u].dp);
                ++p;
            }
            int q = a[v].rz - STRICT_Z;

            ll best = bit.query(q);

            if (best != NEG)
            {
                a[v].dp = max(a[v].dp, best + a[v].w);
            }
        }

        bit.clear();
    }

    // 严格 x 时按整组分治。同值组不会跨过分界。
    vector<int> end_pos;
    void cdq(int l, int r)
    {
        if (l >= r)
        {
            return;
        }
        int mid = (l + r) / 2;
        cdq(l, mid);
        trans(end_pos[l - 1] + 1, end_pos[mid], end_pos[r]);
        cdq(mid + 1, r);
    }

    ll work(vector<Node> src)
    {
        a = move(src);
        n = (int)a.size() - 1;
        if (n <= 0)
        {
            return 0;
        }
        for (int i = 1; i <= n; i++)
        {
            a[i].id = i;
        }
        // x 允许取等时，用 y,z,id 固定合法转移顺序。

        sort(a.begin() + 1, a.end(),
             [](const Node &u, const Node &v)
             {
                 return tie(u.x, u.y, u.z, u.id) < tie(v.x, v.y, v.z, v.id);
             });
        end_pos.assign(1, 0);
        for (int i = 1; i <= n; ++i)
        {
            if (!STRICT_X || i == n || a[i].x != a[i + 1].x)
            {
                end_pos.push_back(i);
            }
        }

        vector<ll> zs;

        for (int i = 1; i <= n; ++i)
        {
            zs.push_back(a[i].z);
        }

        sort(zs.begin(), zs.end());

        zs.erase(unique(zs.begin(), zs.end()), zs.end());

        for (int i = 1; i <= n; ++i)
        {
            a[i].rz = lower_bound(zs.begin(), zs.end(), a[i].z) - zs.begin() + 1;

            a[i].dp = a[i].w;
        }

        bit.init(zs.size());

        cdq(1, (int)end_pos.size() - 1);

        ll ans = NEG;

        for (int i = 1; i <= n; ++i)
        {
            ans = max(ans, a[i].dp);
        }

        return ans;
    }
};
