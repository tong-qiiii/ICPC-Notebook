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

struct PAM {
    int last;
    vector<array<int, 26>> ch;
    vector<int> s, len, fail, num, cnt, occ;

    PAM(const string &t = "")
        : last(1), ch(3), s(1, -1), len({0, 0, -1}),
          fail({0, 2, 2}), num(3), cnt(3), occ(3) {
        for (char c : t) {
            insert(c);
        }
    }

    int get_fail(int u) const {
        int n = (int)s.size() - 1;
        while (s[n - len[u] - 1] != s[n]) {
            u = fail[u];
        }
        return u;
    }

    int insert(char c) {
        int x = c - 'a';
        s.push_back(x);
        int u = get_fail(last);
        if (!ch[u][x]) {
            int v = ch.size();
            len.push_back(len[u] + 2);
            fail.push_back(max(1, ch[get_fail(fail[u])][x]));
            num.push_back(num[fail[v]] + 1);
            cnt.push_back(0);
            ch.push_back({});
            ch[u][x] = v;
        }
        last = ch[u][x];
        cnt[last]++;
        return last;
    }

    void calc_occ() {
        occ = cnt;
        for (int u = (int)ch.size() - 1; u >= 3; u--) {
            occ[fail[u]] += occ[u];
        }
    }
};
