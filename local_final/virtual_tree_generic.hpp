#pragma once
#include <algorithm>
#include <functional>
#include <vector>

// 在 dfn 和 lca 之后引入。dfn 是原树的 DFS 先序编号，点号从 1 开始。
// 每条虚边调用一次 up(父, 子)，子树先于父亲处理。空集返回 0。
int vt(std::vector<int> a, std::function<void(int, int)> up) {
    int k = (int)a.size();
    if (!k) {
        return 0;
    }

    std::sort(a.begin(), a.end(), [](int x, int y) {
        return dfn[x] < dfn[y];
    });

    std::vector<int> s{a[0]};
    for (int i = 1; i <= k; ++i) {
        int p = i == k ? s[0] : lca(s.back(), a[i]);  // 最后一轮退回虚树根
        while (s.back() != p) {
            int x = s.back();
            s.pop_back();
            // 新栈顶和 p 都是 x 的祖先，取更深的一个当父亲。
            if (s.empty() || dfn[s.back()] < dfn[p]) {
                s.push_back(p);
            }
            up(s.back(), x);
        }
        if (i < k && a[i] != p) {
            s.push_back(a[i]);
        }
    }
    return s[0];
}
