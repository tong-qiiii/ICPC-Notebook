// 放在 solve() 内。a[1..k] 是互不相同的关键点，a[0] = 0，dfn[0] = 0。
// cmp 按 dfn 从小到大比较。要求 k >= 1。只使用本次虚树上各点的 vf。
auto vt = [&](vector<int> a) {
    sort(a.begin() + 1, a.end(), cmp);
    // 首点以外，新加入的关键点和分叉点都会在首次读 vf 前被赋值。
    vf[a[1]] = 0;
    for (int i = 1; i + 1 < (int)a.size(); ++i) {
        int v = lca(a[i], a[i + 1]);
        vf[a[i + 1]] = v;
        for (int u = a[i]; u != v; u = vf[u]) {
            if (cmp(vf[u], v)) {
                vf[v] = vf[u];
                vf[u] = v;
            }
        }
    }
    return lca(a[1], a.back());
};
