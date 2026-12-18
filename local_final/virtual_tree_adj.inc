// 放在 solve() 内。a[1..k] 为互异关键点，dfn[0] = 0，cmp 按 dfn 升序比较。
// 返回虚树根，空集返回 0。vg[u] 存本次虚树中 u 的儿子，vf[u] 存父亲。
vector<int> vf(n + 1);
vector<vector<int>> vg(n + 1);
auto vt = [&](vector<int> a) {
    int k = (int)a.size() - 1;
    if (!k) {
        return 0;
    }
    sort(a.begin() + 1, a.end(), cmp);
    vf[a[1]] = 0;
    for (int i = 2; i <= k; ++i) {
        int u = a[i - 1], v = lca(u, a[i]);
        vf[a[i]] = v;
        while (dfn[vf[u]] >= dfn[v]) {
            u = vf[u];
        }
        // v 已经在链上时，跳完恰好有 u == v。只记录新插入的分叉点。
        if (u != v) {
            vf[v] = vf[u];
            vf[u] = v;
            a.push_back(v);
        }
    }

    // 等父亲全部确定后再连边。先清空本次涉及的点，避免清掉刚连上的边。
    for (int i = 1; i < (int)a.size(); ++i) {
        vg[a[i]].clear();
    }
    int rt = 0;
    for (int i = 1; i < (int)a.size(); ++i) {
        int u = a[i];
        if (vf[u]) {
            vg[vf[u]].push_back(u);
        } else {
            rt = u;
        }
    }
    return rt;
};
