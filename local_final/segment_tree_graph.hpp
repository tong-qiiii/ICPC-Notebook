#pragma once
#include <utility>
#include <vector>

// 原图点号为 1 到 n，两棵树共用叶子。每个非叶区间的 mid 唯一。
// 出树节点编号为 n + mid，入树节点编号为 2 * n + mid。
struct Seg {
    int n;
    std::vector<std::vector<std::pair<int, int>>> g;

    Seg(int n) : n(n), g(3 * n) {
        build(1, n);
    }

    void add(int u, int v, int w = 0) {
        g[u].emplace_back(v, w);
    }

    int in(int u) {
        return u <= n ? u : u + n;
    }

    int build(int l, int r) {
        if (l == r) {
            return l;
        }

        int mid = (l + r) / 2;
        int u = n + mid;
        for (int v : {build(l, mid), build(mid + 1, r)}) {
            add(u, v);
            add(in(v), in(u));
        }
        return u;
    }

    // op = 2 从 u 连向 [L, R]，op = 3 从 [L, R] 连向 u。
    void link(int op, int u, int L, int R, int w, int l = 1, int r = 0) {
        if (!r) {
            r = n;
        }
        int mid = (l + r) / 2;

        if (L <= l && r <= R) {
            int v = l == r ? l : n + mid;
            if (op == 2) {
                add(u, v, w);
            } else {
                add(in(v), u, w);
            }
            return;
        }

        if (L <= mid) {
            link(op, u, L, R, w, l, mid);
        }
        if (R > mid) {
            link(op, u, L, R, w, mid + 1, r);
        }
    }
};
