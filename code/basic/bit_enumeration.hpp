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

void work(ull m) {
    // 处理掩码 m
}

void work(int i) {
    // 处理第 i 位，位编号为 0..63
}

void work(ull m, ull s) {
    // 处理 m 的子掩码 s
}

ull full(int n) {
    if (n == 64) {
        return ~0ULL;
    }
    return (1ULL << n) - 1;
}

void mask(int n) {
    ull r = full(n);
    for (ull m = 0; ; ++m) {
        work(m);
        if (m == r) {
            break;
        }
    }
}

void bit(ull m) {
    for (ull s = m; s; s &= s - 1) {
        work(__builtin_ctzll(s));
    }
}

void sub(ull m, bool empty = true) {
    for (ull s = m; ; s = (s - 1) & m) {
        if (s || empty) {
            work(m, s);
        }
        if (s == 0) {
            break;
        }
    }
}

void all(int n, bool empty = true) {
    ull r = full(n);
    for (ull m = 0; ; ++m) {
        sub(m, empty);
        if (m == r) {
            break;
        }
    }
}
