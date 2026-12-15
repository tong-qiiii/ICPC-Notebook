#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
#define ll long long
#endif

struct Query
{
    int l, r, t, id;
};

struct Change
{
    int pos, pre, now; // 兼容旧调用，交换法只读 pos 和 now。
};

template <class Add, class Del>
vector<ll> mo_updates(vector<int> a, vector<Change> chg, vector<Query> q, ll &now,
                      Add add_value, Del del_value)
{
    int n = (int)a.size() - 1;
    int B = max(1, (int)cbrt(1LL * n * n));

    sort(q.begin(), q.end(),
         [&](const Query &A, const Query &B_)
         {
             int al = (A.l - 1) / B;
             int bl = (B_.l - 1) / B;

             if (al != bl)
             {
                 return al < bl;
             }

             int ar = (A.r - 1) / B;
             int br = (B_.r - 1) / B;

             if (ar != br)
             {
                 if (al & 1)
                 {
                     return ar > br;
                 }
                 return ar < br;
             }

             // 时间维奇偶优化
             if (ar & 1)
             {
                 return A.t > B_.t;
             }

             return A.t < B_.t;
         });

    auto add = [&](int p)
    {
        add_value(a[p]);
    };
    auto del = [&](int p)
    {
        del_value(a[p]);
    };
    int L = 1, R = 0, T = 0;
    auto change = [&](int t)
    {
        int p = chg[t].pos;
        bool inside = L <= p && p <= R;
        if (inside)
        {
            del(p);
        }
        swap(a[p], chg[t].now);
        if (inside)
        {
            add(p);
        }
    };
    vector<ll> ans(q.size());

    for (auto [l, r, t, id] : q)
    {
        while (L > l)
        {
            add(--L);
        }
        while (R < r)
        {
            add(++R);
        }
        while (L < l)
        {
            del(L++);
        }
        while (R > r)
        {
            del(R--);
        }

        while (T < t)
        {
            change(++T);
        }
        while (T > t)
        {
            change(T--);
        }

        ans[id] = now;
    }

    return ans;
}
