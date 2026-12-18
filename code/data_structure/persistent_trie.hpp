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

struct PTrie01 {
    using ull = unsigned long long;

    int B;
    vector<array<int, 3>> ch;
    vector<int> cnt, root;

    PTrie01(int n = 0, int B = 30)
        : B(B), ch(1), cnt(1), root(n + 1) {}

    int update(int u, ull x, int d, int b) {
        int v = ch.size();
        ch.push_back(ch[u]);
        cnt.push_back(cnt[u] + d);
        if (b >= 0) {
            int c = ((x >> b) & 1) + 1;
            ch[v][c] = update(ch[u][c], x, d, b - 1);
        }
        return v;
    }

    void modify(int from, int to, ull x, int d = 1) {
        int u = update(root[from], x, d, B);
        if (to >= (int)root.size()) {
            root.resize(to + 1);
        }
        root[to] = u;
    }

    void build(const vector<ull> &a) {
        *this = PTrie01((int)a.size() - 1, B);
        for (int i = 1; i < (int)a.size(); i++) {
            modify(i - 1, i, a[i]);
        }
    }

    ull query(int vl, int vr, ull x, bool mx = true) {
        int u = root[vl], v = root[vr];
        ull ans = 0;
        for (int b = B; b >= 0; b--) {
            int c = (((x >> b) & 1) ^ mx) + 1;
            if (cnt[ch[v][c]] == cnt[ch[u][c]]) {
                c = 3 - c;
            }
            ans |= ull(c - 1) << b;
            u = ch[u][c];
            v = ch[v][c];
        }
        return ans ^ x;
    }
};
