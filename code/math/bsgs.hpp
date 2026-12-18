#pragma once
#include <bits/stdc++.h>
using namespace std;
#ifndef ll
using ll = long long;
#endif
#ifndef ull
using ull = unsigned long long;
#endif
#ifndef db
using db = double;
#endif
using i128 = __int128;

struct BSGS {
    long long mul(long long a, long long b, long long m) {
        return (__int128)a * b % m;
    }

    long long solve(long long a, long long b, long long m) {
        a = ((__int128)a % m + m) % m;
        b = ((__int128)b % m + m) % m;

        long long k = 1 % m, cnt = 0;
        for (long long g = gcd(a, m); g > 1; g = gcd(a, m)) {
            if (b == k) {
                return cnt;
            }
            if (b % g != 0) {
                return -1;
            }
            b /= g;
            m /= g;
            k = mul(k, a / g, m);
            cnt++;
        }
        if (b == k) {
            return cnt;
        }

        long long s = sqrtl(m) + 1, p = 1;
        unordered_map<long long, long long> f;
        for (long long j = 0; j < s; j++) {
            f[mul(b, p, m)] = j;
            p = mul(p, a, m);
        }
        for (long long i = 1; i <= s; i++) {
            k = mul(k, p, m);
            if (f.count(k)) {
                return (__int128)i * s - f[k] + cnt;
            }
        }
        return -1;
    }
};
