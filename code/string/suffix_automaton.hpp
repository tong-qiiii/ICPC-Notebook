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

struct SAM {
    int last;
    long long ans;
    vector<array<int, 26>> ch;
    vector<int> len, link, cnt, occ;

    SAM(const string &s = "")
        : last(1), ans(0), ch(2), len(2), link(2), cnt(2), occ(2) {
        for (char c : s) {
            extend(c);
        }
    }

    int node(int u, int k, int c) {
        ch.push_back(ch[u]);
        len.push_back(k);
        link.push_back(link[u]);
        cnt.push_back(c);
        return (int)ch.size() - 1;
    }

    void extend(char c) {
        int x = c - 'a', u = last, v = node(0, len[last] + 1, 1);
        last = v;
        while (u && !ch[u][x]) {
            ch[u][x] = v;
            u = link[u];
        }
        int q = 1;
        if (u) {
            q = ch[u][x];
            if (len[u] + 1 != len[q]) {
                int p = node(q, len[u] + 1, 0);
                while (u && ch[u][x] == q) {
                    ch[u][x] = p;
                    u = link[u];
                }
                link[q] = p;
                q = p;
            }
        }
        link[v] = q;
        ans += len[v] - len[q];
    }

    void calc_occ() {
        occ = cnt;
        vector<int> c(len[last] + 1), q(ch.size());
        for (int u = 1; u < (int)ch.size(); u++) {
            c[len[u]]++;
        }
        for (int i = 1; i < (int)c.size(); i++) {
            c[i] += c[i - 1];
        }
        for (int u = 1; u < (int)ch.size(); u++) {
            q[c[len[u]]--] = u;
        }
        for (int i = (int)q.size() - 1; i > 1; i--) {
            int u = q[i];
            occ[link[u]] += occ[u];
        }
    }

    long long distinct() const {
        return ans;
    }

    int find(const string &s) const {
        int u = 1;
        for (char c : s) {
            u = ch[u][c - 'a'];
            if (!u) {
                break;
            }
        }
        return u;
    }

    bool contains(const string &s) const {
        return find(s) != 0;
    }

    int count(const string &s) const {
        if (s.empty()) {
            return len[last] + 1;
        }
        return occ[find(s)];
    }

    int lcs_substr(const string &s) const {
        int u = 1, k = 0, ans = 0;
        for (char c : s) {
            int x = c - 'a';
            while (u != 1 && !ch[u][x]) {
                u = link[u];
                k = len[u];
            }
            if (ch[u][x]) {
                u = ch[u][x];
                k++;
            } else {
                k = 0;
            }
            ans = max(ans, k);
        }
        return ans;
    }
};
