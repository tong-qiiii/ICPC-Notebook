// https://www.luogu.com.cn/problem/P3835
#include <bits/stdc++.h>
using namespace std;

struct AVL {
    struct Node {
        int l, r, n, h, mx;
    };
    vector<Node> t;

    Node get(int u) const {
        auto x = t[abs(u)];
        if (u < 0) {
            return {-x.r, -x.l, x.n, x.h, x.mx};
        }
        return x;
    }

    int join(int a, int b) {
        if (!a || !b) {
            return a + b;
        }
        auto x = get(a), y = get(b);
        if (abs(x.h - y.h) <= 1) {
            t.push_back({a, b, x.n + y.n, max(x.h, y.h) + 1, max(x.mx, y.mx)});
            return (int)t.size() - 1;
        }
        if (x.h < y.h) {
            return -join(-b, -a);
        }
        if (t[abs(x.l)].h == y.h) {
            auto z = get(x.r);
            return join(join(x.l, z.l), join(z.r, b));
        }
        return join(x.l, join(x.r, b));
    }

    // 叶子从小到大排列，求严格小于 x 的个数。
    int cnt(int u, int x) const {
        auto a = get(u);
        if (!u || a.mx < x) {
            return a.n;
        }
        if (a.n == 1) {
            return 0;
        }
        auto &b = t[abs(a.l)];
        if (b.mx >= x) {
            return cnt(a.l, x);
        }
        return b.n + cnt(a.r, x);
    }

    int kth(int u, int k) const {
        if (k < 1) {
            return -INT_MAX;
        }
        auto a = get(u);
        if (k > a.n) {
            return INT_MAX;
        }
        if (a.n == 1) {
            return a.mx;
        }
        int s = t[abs(a.l)].n;
        if (k <= s) {
            return kth(a.l, k);
        }
        return kth(a.r, k - s);
    }

    // v 为插入的新叶子，删除时 v = 0。只沿一条路径重建，节省版本空间。
    int edit(int u, int x, int v) {
        auto a = get(u);
        if (!u || x > a.mx) {
            return join(u, v);
        }
        if (a.n == 1) {
            if (!v && x == a.mx) {
                return 0;
            }
            return join(v, u);
        }
        int l = a.l, r = a.r;
        if (t[abs(l)].mx >= x) {
            l = edit(l, x, v);
        } else {
            r = edit(r, x, v);
        }
        if (l == a.l && r == a.r) {
            return u;
        }
        return join(l, r);
    }
};

void solve() {
    int q;
    cin >> q;
    AVL tr;
    tr.t.reserve(24 * q + 1);
    tr.t.resize(q + 1);
    vector<int> rt(q + 1);
    for (int i = 1; i <= q; ++i) {
        int v, op, x;
        cin >> v >> op >> x;
        int u = rt[v];
        if (op == 1) {
            tr.t[i] = {0, 0, 1, 1, x};
            u = tr.edit(u, x, i);
        } else if (op == 2) {
            u = tr.edit(u, x, 0);
        } else if (op == 3) {
            cout << tr.cnt(u, x) + 1 << '\n';
        } else if (op == 4) {
            cout << tr.kth(u, x) << '\n';
        } else if (op == 5) {
            cout << tr.kth(u, tr.cnt(u, x)) << '\n';
        } else {
            cout << tr.kth(u, tr.cnt(u, x + 1) + 1) << '\n';
        }
        rt[i] = u;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
