// https://www.luogu.com.cn/problem/P5055
#include <bits/stdc++.h>
using namespace std;

struct AVL {
    struct Node {
        int l, r, n, h;
        long long s;
    };
    vector<Node> t;

    Node get(int u) const {
        auto x = t[abs(u)];
        if (u < 0) {
            return {-x.r, -x.l, x.n, x.h, x.s};
        }
        return x;
    }

    int join(int a, int b) {
        if (!a || !b) {
            return a + b;
        }
        auto x = get(a), y = get(b);
        if (abs(x.h - y.h) <= 1) {
            t.push_back({a, b, x.n + y.n, max(x.h, y.h) + 1, x.s + y.s});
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

    // 按前 k 个和其余元素分裂，只遍历一次分界路径。
    pair<int, int> split(int u, int k) {
        auto x = get(u);
        if (k == 0) {
            return {0, u};
        }
        if (k == x.n) {
            return {u, 0};
        }
        int s = t[abs(x.l)].n;
        if (k == s) {
            return {x.l, x.r};
        }
        if (k < s) {
            auto [a, b] = split(x.l, k);
            return {a, join(b, x.r)};
        }
        auto [a, b] = split(x.r, k - s);
        return {join(x.l, a), b};
    }

    // 只在区间跨过左右儿子的分界时分裂。A B | C D 变为 A -C | -B D。
    int rev(int u, int l, int r) {
        auto x = get(u);
        if (l == 1 && r == x.n) {
            return -u;
        }
        int k = t[abs(x.l)].n;
        if (r <= k) {
            return join(rev(x.l, l, r), x.r);
        }
        if (l > k) {
            return join(x.l, rev(x.r, l - k, r - k));
        }
        auto [a, b] = split(x.l, l - 1);
        auto [c, d] = split(x.r, r - k);
        return join(join(a, -c), join(-b, d));
    }

    // v 非零时插在前 k 个之后，v 为零时删掉第 k 个。
    int edit(int u, int k, int v) {
        auto x = get(u);
        if (v && k == x.n) {
            return join(u, v);
        }
        if (v && !k) {
            return join(v, u);
        }
        if (x.n == 1) {
            return 0;
        }
        int s = t[abs(x.l)].n;
        if (k <= s) {
            return join(edit(x.l, k, v), x.r);
        }
        return join(x.l, edit(x.r, k - s, v));
    }

    // 前 k 个元素的和，直接读取已有节点。
    long long pre(int u, int k) const {
        if (k == 0) {
            return 0;
        }
        auto x = get(u);
        if (k == x.n) {
            return x.s;
        }
        auto &a = t[abs(x.l)];
        if (k <= a.n) {
            return pre(x.l, k);
        }
        return a.s + pre(x.r, k - a.n);
    }
};

void solve() {
    int q;
    cin >> q;
    AVL tr;
    tr.t.reserve(80 * q + 1);
    tr.t.resize(q + 1);
    vector<int> rt(q + 1);
    long long last = 0;
    auto read = [&]() {
        long long x;
        cin >> x;
        return (int)(x ^ last);
    };

    for (int i = 1; i <= q; ++i) {
        int v, op;
        cin >> v >> op;
        int u = rt[v], l = read();
        if (op == 1) {
            tr.t[i] = {0, 0, 1, 1, read()};
            u = tr.edit(u, l, i);
        } else if (op == 2) {
            u = tr.edit(u, l, 0);
        } else if (op == 3) {
            int r = read();
            if (l < r) {
                u = tr.rev(u, l, r);
            }
        } else {
            int r = read();
            last = tr.pre(u, r) - tr.pre(u, l - 1);
            cout << last << '\n';
        }
        rt[i] = u;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
