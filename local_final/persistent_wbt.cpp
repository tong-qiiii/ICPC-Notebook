#include <bits/stdc++.h>
using namespace std;

struct WBT {
    struct Node {
        int l, r, n;
        long long s;
    };
    vector<Node> t;

    // 叶子存值。负编号表示倒着读，0 表示空树。
    Node get(int u) {
        auto x = t[abs(u)];
        if (u < 0) {
            return {-x.r, -x.l, x.n, x.s};
        }
        return x;
    }

    // 非空左右子树的元素数之比不超过 3。只拆偏大的那一侧。
    int join(int a, int b) {
        if (!a || !b) {
            return a + b;
        }
        auto x = get(a), y = get(b);
        if (y.n > 3 * x.n) {
            return -join(-b, -a);
        }
        if (x.n > 3 * y.n) {
            // 整棵左树超过其左孩子的三倍，说明内侧过大，再拆一层。
            if (x.n > 3 * get(x.l).n) {
                auto z = get(x.r);
                return join(join(x.l, z.l), join(z.r, b));
            }
            return join(x.l, join(x.r, b));
        }
        t.push_back({a, b, x.n + y.n, x.s + y.s});
        return (int)t.size() - 1;
    }

    // 取 [l, r] 与当前序列的交集。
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
    WBT tr;
    tr.t.resize(q + 1); // 1..q 预留给叶子，内部节点追加在后面。
    vector<int> rt(q + 1);
    for (int i = 1; i <= q; ++i) {
        int v, op, l;
        cin >> v >> op >> l;
        int u = rt[v], r = l, m = 0;
        if (op == 1) {
            tr.t[i] = {0, 0, 1, 0};
            cin >> tr.t[i].s;
            m = i;
            ++l;
        } else if (op >= 3) {
            cin >> r;
            int p = (int)tr.t.size();
            m = -tr.cut(u, l, r);
            if (op == 4) {
                cout << tr.get(m).s << '\n';
                tr.t.resize(p);
                rt[i] = u;
                continue;
            }
        }
        // 将 [l, r] 替换成 m，插入时区间为空，删除时 m 为空。
        int a = tr.cut(u, 1, l - 1), b = tr.cut(u, r + 1, q);
        rt[i] = tr.join(tr.join(a, m), b);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
