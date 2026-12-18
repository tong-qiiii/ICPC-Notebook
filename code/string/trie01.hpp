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

struct Trie01 {
    using ull = unsigned long long;
    int B;
    vector<array<int, 3>> ch;
    vector<int> cnt;

    Trie01(int B = 30) : B(B), ch(2), cnt(2) {}

    void add(ull x, int d = 1) {
        if (!d) {
            return;
        }
        int u = 1;
        cnt[u] += d;
        for (int i = B; i >= 0; i--) {
            int c = (x >> i & 1) + 1;
            if (!ch[u][c]) {
                ch[u][c] = ch.size();
                ch.push_back({});
                cnt.push_back(0);
            }
            u = ch[u][c];
            cnt[u] += d;
        }
    }

    ull query(ull x, bool mx = true) const {
        int u = 1;
        ull y = 0;
        for (int i = B; i >= 0; i--) {
            int c = ((x >> i & 1) ^ mx) + 1;
            if (!cnt[ch[u][c]]) {
                c = 3 - c;
            }
            u = ch[u][c];
            y |= ull(c - 1) << i;
        }
        return x ^ y;
    }
};
