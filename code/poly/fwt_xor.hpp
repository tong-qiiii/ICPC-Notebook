#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
#define ll long long
#endif

#include "ntt.hpp"
namespace poly998
{
enum class BitOp
{
    Xor,
    Or,
    And
};
inline vector<int> bit_convolution(vector<int> a, vector<int> b, BitOp op)
{
    if (a.empty() || b.empty())
    {
        return {};
    }

    int n = 1;
    while (n < (int)max(a.size(), b.size()))
    {
        n <<= 1;
    }

    a.resize(n);
    b.resize(n);

    for (int &x : a)
    {
        x = norm(x);
    }
    for (int &x : b)
    {
        x = norm(x);
    }

    auto fwt = [&](vector<int> &v, bool inv)
    {
        for (int len = 1; len < n; len *= 2)
        {
            for (int i = 0; i < n; i += len * 2)
            {
                for (int j = i; j < i + len; ++j)
                {
                    int &u = v[j], &w = v[j + len];
                    if (op == BitOp::Xor)
                    {
                        int d = u - w;
                        u += w;
                        w = d;
                    }
                    else if (op == BitOp::Or)
                    {
                        if (inv)
                        {
                            w -= u;
                        }
                        else
                        {
                            w += u;
                        }
                    }
                    else
                    {
                        if (inv)
                        {
                            u -= w;
                        }
                        else
                        {
                            u += w;
                        }
                    }
                    if (u >= MOD)
                    {
                        u -= MOD;
                    }
                    if (w >= MOD)
                    {
                        w -= MOD;
                    }
                    if (u < 0)
                    {
                        u += MOD;
                    }
                    if (w < 0)
                    {
                        w += MOD;
                    }
                }
            }
        }
    };
    fwt(a, false);
    fwt(b, false);
    for (int i = 0; i < n; ++i)
    {
        a[i] = (ll)a[i] * b[i] % MOD;
    }
    fwt(a, true);
    if (op == BitOp::Xor)
    {
        int iv = invmod(n);
        for (int &v : a)
        {
            v = (ll)v * iv % MOD;
        }
    }
    return a;
}
inline vector<int> xor_convolution(vector<int> a, vector<int> b)
{
    return bit_convolution(move(a), move(b), BitOp::Xor);
}
} // namespace poly998
