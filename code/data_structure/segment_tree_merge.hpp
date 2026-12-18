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

struct SegMerge {
    int m;
    vector<int> root;
    vector<array<int, 2>> ch;
    vector<pair<long long, int>> mx;

    SegMerge(int n, int m) : m(m), root(n + 1), ch(1), mx(1) {}

    int node() {
        ch.push_back({});
        mx.push_back({});
        return ch.size() - 1;
    }

    int pull(int u, int l, int r) {
        ch[u] = {l, r};
        mx[u] = max(mx[l], mx[r]);
        return u;
    }

    int modify(int u, int l, int r, int p, long long d) {
        if (!u) {
            u = node();
        }
        if (l == r) {
            mx[u] = max(make_pair(mx[u].first + d, -l), mx[0]);
            return u;
        }
        int mid = l + (r - l) / 2;
        if (p <= mid) {
            return pull(u, modify(ch[u][0], l, mid, p, d), ch[u][1]);
        }
        return pull(u, ch[u][0], modify(ch[u][1], mid + 1, r, p, d));
    }

    void add(int id, int p, long long d) {
        root[id] = modify(root[id], 1, m, p, d);
    }

    int merge(int u, int v, int l = 1, int r = -1) {
        if (r == -1) {
            r = m;
        }
        if (!u || !v) {
            return u + v;
        }
        if (l == r) {
            mx[u].first += mx[v].first;
            mx[u].second = min(mx[u].second, mx[v].second);
            return u;
        }
        int mid = l + (r - l) / 2;
        return pull(u, merge(ch[u][0], ch[v][0], l, mid),
                    merge(ch[u][1], ch[v][1], mid + 1, r));
    }

    pair<int, int> split(int u, int ql, int qr, int l = 1, int r = -1) {
        if (r == -1) {
            r = m;
        }
        if (!u || qr < l || r < ql) {
            return {u, 0};
        }
        if (ql <= l && r <= qr) {
            return {0, u};
        }
        int mid = l + (r - l) / 2;
        auto [a, b] = split(ch[u][0], ql, qr, l, mid);
        auto [c, d] = split(ch[u][1], ql, qr, mid + 1, r);
        if (!b && !d) {
            return {pull(u, a, c), 0};
        }
        return {pull(u, a, c), pull(node(), b, d)};
    }
};
