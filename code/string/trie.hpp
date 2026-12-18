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

struct Trie {
    vector<array<int, 27>> ch;
    vector<int> siz, cnt;

    Trie() : ch(2), siz(2), cnt(2) {}

    void init() {
        ch.assign(2, {});
        siz.assign(2, 0);
        cnt.assign(2, 0);
    }

    int insert(const string &s) {
        int u = 1;
        siz[u]++;
        for (char c : s) {
            int v = c - 'a' + 1;
            if (!ch[u][v]) {
                ch[u][v] = ch.size();
                ch.push_back({});
                siz.push_back(0);
                cnt.push_back(0);
            }
            u = ch[u][v];
            siz[u]++;
        }
        cnt[u]++;
        return u;
    }

    int find(const string &s) const {
        int u = 1;
        for (char c : s) {
            u = ch[u][c - 'a' + 1];
            if (!u) {
                return 0;
            }
        }
        return u;
    }

    int count_word(const string &s) const {
        return cnt[find(s)];
    }

    int count_prefix(const string &s) const {
        return siz[find(s)];
    }
};
