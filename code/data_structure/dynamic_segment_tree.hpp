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

struct DynSeg {
    struct Node {
        int lc, tag;
        long long sum;

        Node(long long sum = 0) : lc(0), tag(1), sum(sum) {}
    };

    long long n;
    vector<Node> tr;

    DynSeg(long long n = 0) : n(n), tr{Node(), Node(n)} {}

    void apply(int p, long long len, int v) {
        tr[p].sum = len * v;
        tr[p].tag = v;
    }

    void push(int p, long long l, long long r) {
        long long m = l + (r - l) / 2;
        if (!tr[p].lc) {
            tr[p].lc = tr.size();
            tr.resize(tr.size() + 2);
        }
        if (tr[p].tag != -1) {
            apply(tr[p].lc, m - l + 1, tr[p].tag);
            apply(tr[p].lc + 1, r - m, tr[p].tag);
            tr[p].tag = -1;
        }
    }

    void pull(int p) {
        tr[p].sum = tr[tr[p].lc].sum + tr[tr[p].lc + 1].sum;
    }

    void modify(int p, long long l, long long r,
                long long ql, long long qr, int v) {
        if (tr[p].tag == v || (ql <= l && r <= qr)) {
            apply(p, r - l + 1, v);
            return;
        }
        push(p, l, r);
        long long m = l + (r - l) / 2;
        if (ql <= m) {
            modify(tr[p].lc, l, m, ql, qr, v);
        }
        if (qr > m) {
            modify(tr[p].lc + 1, m + 1, r, ql, qr, v);
        }
        pull(p);
    }

    void assign(long long l, long long r, int v) {
        l = max(l, 1LL);
        r = min(r, n);
        if (l <= r) {
            modify(1, 1, n, l, r, v);
        }
    }

    long long remain() const {
        return tr[1].sum;
    }

    long long occupied() const {
        return n - remain();
    }
};
