#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
#define ll long long
#endif

// 先约去不互质的因子，剩余方程为 k * a^x = b (mod m)。
inline ll discrete_log(ll a, ll b, ll m, bool extended)
{
    using i128 = __int128_t;
    auto norm = [&](ll x)
    {
        x %= m;
        if (x < 0)
        {
            x += m;
        }
        return x;
    };
    auto mul = [&](ll x, ll y) -> ll
    {
        return (i128)x * y % m;
    };
    a = norm(a);
    b = norm(b);
    ll k = 1 % m, cnt = 0;
    while (k != b)
    {
        ll g = gcd(a, m);
        if (g == 1)
        {
            break;
        }
        if (!extended || b % g)
        {
            return -1;
        }
        m /= g;
        b /= g;
        k = mul(k, a / g);
        ++cnt;
    }
    if (k == b)
    {
        return cnt;
    }
    ll n = sqrtl(m);
    while ((i128)n * n < m)
    {
        ++n;
    }
    // x=i*n-j。同一个余数只留最大的 j，首个命中即最小解。
    unordered_map<ll, ll> pos;
    ll step = 1;
    for (ll j = 0; j < n; ++j)
    {
        pos[mul(b, step)] = j;
        step = mul(step, a);
    }
    for (ll i = 1; i <= n; ++i)
    {
        k = mul(k, step);
        auto it = pos.find(k);
        if (it != pos.end())
        {
            return (ll)((i128)i * n - it->second + cnt);
        }
    }
    return -1;
}
inline ll BSGS(ll a, ll b, ll mod)
{
    return discrete_log(a, b, mod, false);
}
inline ll exBSGS(ll a, ll b, ll mod)
{
    return discrete_log(a, b, mod, true);
}
