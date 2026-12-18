#pragma once
#include <algorithm>
#include <utility>
#include <vector>
using namespace std;

struct Unicyclic {
    int n;
    vector<vector<pair<int, int>>> g;
    vector<pair<int, int>> fa, ans;
    vector<bool> vis;
    vector<vector<int>> cyc, edge;

    Unicyclic(int n) : n(n), g(n + 1), fa(n + 1), ans(1), vis(n + 1), cyc(1), edge(1) {}

    int add(int u, int v) {
        int id = ans.size();
        ans.push_back({0, 0});
        g[u].push_back({v, id});
        g[v].push_back({u, id});
        return id;
    }

    void dfs(int u) {
        vis[u] = true;
        for (auto [v, id] : g[u]) {
            if (ans[id].first) {
                continue;
            }
            ans[id] = {v, u};
            if (!vis[v]) {
                fa[v] = {u, id};
                dfs(v);
            } else {
                cyc.emplace_back(1);
                edge.emplace_back(1);
                for (int w = u; w != v; w = fa[w].first) {
                    cyc.back().push_back(w);
                    edge.back().push_back(fa[w].second);
                }
                cyc.back().push_back(v);
                edge.back().push_back(id);
                for (int w = v; fa[w].first; w = fa[w].first) {
                    auto [p, e] = fa[w];
                    ans[e] = {p, w};
                }
            }
        }
    }

    void work(bool out = false) {
        fill(fa.begin(), fa.end(), pair<int, int>{0, 0});
        fill(ans.begin(), ans.end(), pair<int, int>{0, 0});
        fill(vis.begin(), vis.end(), false);
        cyc.resize(1);
        edge.resize(1);
        for (int u = 1; u <= n; u++) {
            if (!vis[u]) {
                dfs(u);
            }
        }
        if (out) {
            for (int id = 1; id < int(ans.size()); id++) {
                swap(ans[id].first, ans[id].second);
            }
            for (int k = 1; k < int(cyc.size()); k++) {
                reverse(cyc[k].begin() + 2, cyc[k].end());
                reverse(edge[k].begin() + 1, edge[k].end());
            }
        }
    }
};
