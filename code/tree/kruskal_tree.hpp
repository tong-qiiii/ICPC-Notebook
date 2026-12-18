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

struct KRT {
    int tot;
    vector<int> fa, up, bel, siz, dfn, roots;
    vector<long long> val;

    int find(int u) {
        if (bel[u] != u) {
            bel[u] = find(bel[u]);
        }
        return bel[u];
    }

    KRT(int n, vector<tuple<long long, int, int>> &e)
        : tot(n), fa(2 * n + 1), up(fa), bel(fa), siz(2 * n + 1, 1), dfn(fa), val(2 * n + 1) {
        iota(bel.begin(), bel.end(), 0);
        sort(e.begin(), e.end());
        for (auto [w, u, v] : e) {
            u = find(u);
            v = find(v);
            if (u == v) {
                continue;
            }
            val[++tot] = w;
            fa[u] = fa[v] = tot;
            bel[u] = bel[v] = tot;
            siz[tot] = siz[u] + siz[v];
            dfn[v] = siz[u];
        }

        vector<int> dep(tot + 1);
        for (int u = tot, pos = 1; u; u--) {
            int p = fa[u], v = up[p];
            if (!p) {
                roots.push_back(u);
                dfn[u] = pos;
                pos += siz[u];
                up[u] = u;
                continue;
            }
            bel[u] = bel[p];
            dfn[u] += dfn[p];
            dep[u] = dep[p] + 1;
            up[u] = p;
            if (dep[p] - dep[v] == dep[v] - dep[up[v]]) {
                up[u] = up[v];
            }
        }
    }

    bool anc(int u, int v) const {
        return dfn[u] <= dfn[v] && dfn[v] + siz[v] <= dfn[u] + siz[u];
    }

    int lca(int u, int v) const {
        if (bel[u] != bel[v]) {
            return 0;
        }
        while (!anc(u, v)) {
            if (anc(up[u], v)) {
                u = fa[u];
            } else {
                u = up[u];
            }
        }
        return u;
    }

    int climb(int u, long long x) const {
        while (fa[u] && val[fa[u]] <= x) {
            if (val[up[u]] <= x) {
                u = up[u];
            } else {
                u = fa[u];
            }
        }
        return u;
    }
};
