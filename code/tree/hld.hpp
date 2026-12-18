#pragma once
#include <utility>
#include <vector>
using namespace std;

struct HLD {
    vector<int> fa, dep, siz, son, top, dfn;

    void build(const vector<vector<int>> &g, int root = 1) {
        fa = dep = siz = son = top = dfn = vector<int>(g.size());
        if (g.size() <= 1) {
            return;
        }

        auto dfs1 = [&](auto &&self, int u, int p) -> void {
            fa[u] = p;
            dep[u] = dep[p] + 1;
            siz[u] = 1;
            for (int v : g[u]) {
                if (v != p) {
                    self(self, v, u);
                    siz[u] += siz[v];
                    if (siz[v] > siz[son[u]]) {
                        son[u] = v;
                    }
                }
            }
        };
        dfs1(dfs1, root, 0);

        int timer = 0;
        auto dfs2 = [&](auto &&self, int u, int t) -> void {
            top[u] = t;
            dfn[u] = ++timer;
            if (son[u]) {
                self(self, son[u], t);
            }
            for (int v : g[u]) {
                if (v != fa[u] && v != son[u]) {
                    self(self, v, v);
                }
            }
        };
        dfs2(dfs2, root, root);
    }

    pair<int, int> subtree(int u) const {
        return {dfn[u], dfn[u] + siz[u] - 1};
    }

    int lca(int u, int v) const {
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) {
                swap(u, v);
            }
            u = fa[top[u]];
        }
        if (dep[u] < dep[v]) {
            return u;
        }
        return v;
    }

    vector<pair<int, int>> path(int u, int v, bool edge = false) const {
        vector<pair<int, int>> ans;
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) {
                swap(u, v);
            }
            ans.emplace_back(dfn[top[u]], dfn[u]);
            u = fa[top[u]];
        }
        if (dep[u] > dep[v]) {
            swap(u, v);
        }
        if (!edge || u != v) {
            ans.emplace_back(dfn[u] + edge, dfn[v]);
        }
        return ans;
    }
};
