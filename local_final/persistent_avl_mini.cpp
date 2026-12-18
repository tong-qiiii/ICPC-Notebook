#include <bits/stdc++.h>
using namespace std;

struct AVL {
    struct Node {
        int l, r, n, h;
        long long s;
    };
    vector<Node> t;

    Node get(int u) {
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
        if (x.h < y.h) {
            return -join(-b, -a);
        }
        if (x.h <= y.h + 1) {
            t.push_back({a, b, x.n + y.n, x.h + 1, x.s + y.s});
            return (int)t.size() - 1;
        }
        if (get(x.l).h == y.h) {
            auto z = get(x.r);
            return join(join(x.l, z.l), join(z.r, b));
        }
        return join(x.l, join(x.r, b));
    }

    // 取与 [l, r] 重叠的部分，允许边界超出当前子树。
    int cut(int u, int l, int r) {
        auto x = get(u);
        if (r < 1 || l > x.n || l > r) {
            return 0;
        }
        if (l <= 1 && r >= x.n) {
            return u;
        }
        int k = get(x.l).n;
        return join(cut(x.l, l, r), cut(x.r, l - k, r - k));
    }
};

// 版本 0 为空。v 1 k x 插到前 k 个之后，v 2 k 删除第 k 个，
// v 3 l r 翻转，v 4 l r 求和。每次操作都生成一个版本。
void solve() {
    int q;
    cin >> q;
    AVL tr;
    tr.t.resize(q + 1); // 0 为空，1..q 留给叶子，内部节点追加在后面。
    vector<int> rt(q + 1);
    for (int i = 1; i <= q; ++i) {
        int v, op, l;
        cin >> v >> op >> l;
        int u = rt[v], r = l, m = 0;
        if (op == 1) {
            tr.t[i] = {0, 0, 1, 1, 0};
            cin >> tr.t[i].s;
            m = i;
            ++l;
        } else if (op >= 3) {
            cin >> r;
            int p = (int)tr.t.size();
            m = -tr.cut(u, l, r); // 翻转不改变区间和。
            if (op == 4) {
                cout << tr.get(m).s << '\n';
                tr.t.resize(p);
                rt[i] = u;
                continue;
            }
        }
        int a = tr.cut(u, 1, l - 1), b = tr.cut(u, r + 1, q);
        rt[i] = tr.join(tr.join(a, m), b);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
