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

struct Hash {
    static ull seed() {
        static const ull s = chrono::steady_clock::now().time_since_epoch().count();
        return s;
    }

    ull operator()(ull x) const {
        x += seed() + 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    template <class A, class B>
    ull operator()(const pair<A, B> &p) const {
        ull x = (*this)(hash<A>{}(p.first));
        return (*this)(x ^ hash<B>{}(p.second));
    }
};
