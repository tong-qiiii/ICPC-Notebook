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

struct AC {
    using ll = long long;

    vector<array<int, 27>> ch;
    vector<int> fail, q, pos;
    bool built;

    AC() : ch(2), fail(2), q{0, 1}, pos(1), built(false) {
        ch[0].fill(1);
    }

    int insert(const string &s) {
        assert(!built && !s.empty());
        int u = 1;
        for (char c : s) {
            assert('a' <= c && c <= 'z');
            int x = c - 'a' + 1;
            if (!ch[u][x]) {
                ch[u][x] = ch.size();
                ch.push_back({});
                fail.push_back(1);
            }
            u = ch[u][x];
        }
        pos.push_back(u);
        return (int)pos.size() - 1;
    }

    void build() {
        if (built) {
            return;
        }
        for (int i = 1; i < (int)q.size(); i++) {
            int u = q[i];
            for (int c = 1; c <= 26; c++) {
                int v = ch[u][c];
                if (v) {
                    fail[v] = ch[fail[u]][c];
                    q.push_back(v);
                } else {
                    ch[u][c] = ch[fail[u]][c];
                }
            }
        }
        built = true;
    }

    vector<ll> count(const string &s) const {
        assert(built);
        vector<ll> cnt(ch.size()), ans(pos.size());
        int u = 1;
        for (char c : s) {
            if (c < 'a' || c > 'z') {
                u = 1;
            } else {
                u = ch[u][c - 'a' + 1];
                cnt[u]++;
            }
        }
        for (int i = (int)q.size() - 1; i > 1; i--) {
            int v = q[i];
            cnt[fail[v]] += cnt[v];
        }
        for (int i = 1; i < (int)pos.size(); i++) {
            ans[i] = cnt[pos[i]];
        }
        return ans;
    }
};
