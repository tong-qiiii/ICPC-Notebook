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

struct LCT {
    vector<array<int, 2>> ch;
    vector<int> fa, siz, rev;
    vector<long long> val, sum, tag;

    LCT(int n = 0) : ch(n + 1), fa(n + 1), siz(n + 1, 1),
                     rev(n + 1), val(n + 1), sum(n + 1), tag(n + 1) {
        siz[0] = 0;
    }

    bool isroot(int u) {
        return ch[fa[u]][0] != u && ch[fa[u]][1] != u;
    }

    void pull(int u) {
        int l = ch[u][0], r = ch[u][1];
        siz[u] = siz[l] + siz[r] + 1;
        sum[u] = sum[l] + val[u] + sum[r];
    }

    void apply(int u, long long w, bool r = false) {
        if (u) {
            val[u] += w;
            sum[u] += w * siz[u];
            tag[u] += w;
            if (r) {
                swap(ch[u][0], ch[u][1]);
                rev[u] ^= 1;
            }
        }
    }

    void push(int u) {
        for (int v : ch[u]) {
            apply(v, tag[u], rev[u]);
        }
        tag[u] = 0;
        rev[u] = 0;
    }

    void down(int u) {
        if (!isroot(u)) {
            down(fa[u]);
        }
        push(u);
    }

    void rotate(int u) {
        int v = fa[u], p = fa[v], d = (ch[v][1] == u);
        int w = ch[u][d ^ 1];
        if (!isroot(v)) {
            ch[p][ch[p][1] == v] = u;
        }
        fa[u] = p;
        ch[v][d] = w;
        if (w) {
            fa[w] = v;
        }
        ch[u][d ^ 1] = v;
        fa[v] = u;
        pull(v);
        pull(u);
    }

    void splay(int u) {
        down(u);
        while (!isroot(u)) {
            int v = fa[u], p = fa[v];
            if (!isroot(v)) {
                if ((ch[v][1] == u) == (ch[p][1] == v)) {
                    rotate(v);
                } else {
                    rotate(u);
                }
            }
            rotate(u);
        }
    }

    void access(int u) {
        for (int v = 0, p = u; p; v = p, p = fa[p]) {
            splay(p);
            ch[p][1] = v;
            pull(p);
        }
        splay(u);
    }

    void makeroot(int u) {
        access(u);
        apply(u, 0, true);
    }

    int findroot(int u) {
        access(u);
        push(u);
        while (ch[u][0]) {
            u = ch[u][0];
            push(u);
        }
        splay(u);
        return u;
    }

    bool connected(int u, int v) {
        return findroot(u) == findroot(v);
    }

    void split(int u, int v) {
        makeroot(u);
        access(v);
    }

    bool link(int u, int v) {
        makeroot(u);
        if (findroot(v) == u) {
            return false;
        }
        fa[u] = v;
        return true;
    }

    bool cut(int u, int v) {
        split(u, v);
        if (ch[v][0] != u || ch[u][1]) {
            return false;
        }
        ch[v][0] = 0;
        fa[u] = 0;
        pull(v);
        return true;
    }

    void set_val(int u, long long w) {
        access(u);
        val[u] = w;
        pull(u);
    }

    void path_add(int u, int v, long long w) {
        split(u, v);
        apply(v, w);
    }

    long long path_sum(int u, int v) {
        split(u, v);
        return sum[v];
    }
};
