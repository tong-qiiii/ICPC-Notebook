#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>
using namespace std;

#ifdef TEST_SHORT
#include "../../output/jump_graph_linear_short.hpp"
#else
#include "../../code/graph/jump_graph_linear.hpp"
#endif

void solve() {
    mt19937 rng(1215);
    int cases = 0, mx = 0;

    auto check = [&](const vector<vector<int>> &tree, int root, int s, int u, int v, bool rev, const vector<int> &on) {
        JumpGraphLinear jg(tree, root);
        int n = jg.n;
        assert(jg.tot == 3 * n && int(jg.g.size()) == 3 * n + 1);
        vector<int> before(jg.tot + 1);
        for (int a = 1; a <= jg.tot; ++a) {
            before[a] = int(jg.g[a].size());
        }
        assert(accumulate(before.begin(), before.end(), 0) <= 6 * n);

        int p = 0;
        for (int a = 1; a <= n; ++a) {
            if (on[a] && (!p || jg.dep[a] < jg.dep[p])) {
                p = a;
            }
        }
#ifndef TEST_SHORT
        assert(jg.kth(u, -1) == 0 && jg.kth(u, jg.dep[u]) == 0);
        assert(jg.lca(u, v) == p);
#endif
        assert(jg.link(0, u, v) == p);
        for (int a = 1; a <= jg.tot; ++a) {
            assert(int(jg.g[a].size()) == before[a]);
        }
        int meet = jg.link(s, u, v, rev);
        assert(meet == p);

        // 区分新边与辅助边。反向操作把边倒过来，再逐块展开。
        vector<vector<int>> g(jg.tot + 1);
        vector<int> blocks;
        for (int a = 1; a <= jg.tot; ++a) {
            int i = 0;
            for (int b : jg.g[a]) {
                int from = a, to = b;
                if (rev) {
                    swap(from, to);
                }
                if (++i > before[a]) {
                    assert(from == s);
                    blocks.push_back(to);
                } else {
                    g[from].push_back(to);
                }
            }
        }

        int levels = 0;
        for (int a = n + 1; a > 1; a >>= 1) {
            ++levels;
        }
        assert(!blocks.empty() && int(blocks.size()) <= 6 * levels + 1);
        mx = max(mx, int(blocks.size()));
        vector<int> cnt(n + 1);
        auto expand = [&](auto &&self, int u) -> void {
            if (u <= n) {
                ++cnt[u];
                return;
            }
            for (int v : g[u]) {
                self(self, v);
            }
        };
        for (int a : blocks) {
            expand(expand, a);
        }
        assert(cnt == on);
        ++cases;
    };

    for (int tc = 1; tc <= 80; ++tc) {
        int n = tc % 20 + 1;
        vector<vector<int>> tree(n + 1);
        for (int u = 2; u <= n; ++u) {
            int v = rng() % (u - 1) + 1;
            if (tc <= 20) {
                v = u - 1;
            } else if (tc <= 40) {
                v = 1;
            }
            tree[u].push_back(v);
            tree[v].push_back(u);
        }
        for (int u = 1; u <= n; ++u) {
            vector<int> par(n + 1);
            auto dfs = [&](auto &&self, int u, int p) -> void {
                par[u] = p;
                for (int v : tree[u]) {
                    if (v != p) {
                        self(self, v, u);
                    }
                }
            };
            dfs(dfs, u, 0);
            for (int v = 1; v <= n; ++v) {
                vector<int> on(n + 1);
                for (int a = v; a; a = par[a]) {
                    on[a] = 1;
                }
                for (int root : {1, n, int(rng() % n) + 1}) {
                    int s = rng() % n + 1;
                    for (int rev : {0, 1}) {
                        check(tree, root, s, u, v, rev, on);
                    }
                }
            }
        }
    }
    cout << "PASS " << cases << " exact expansions, max small case " << mx << '\n';

    int n = 100000;
    vector<vector<int>> chain(n + 1);
    for (int u = 2; u <= n; ++u) {
        chain[u].push_back(u - 1);
        chain[u - 1].push_back(u);
    }
    for (int root : {1, 27, 50000, n}) {
        vector<int> on(n + 1, 1);
        on[0] = 0;
        for (int rev : {0, 1}) {
            check(chain, root, 1, 1, n, rev, on);
        }
        JumpGraphLinear jg(chain, root);
        for (int u = 1; u <= n; ++u) {
            assert(jg.link(0, u, root) == root);
#ifndef TEST_SHORT
            int dist = abs(u - root);
            assert(jg.kth(u, dist) == root);
            assert(jg.lca(u, root) == root);
            if (u != root) {
                assert(jg.next_on_path(u, root) == jg.fa[u]);
            }
#endif
        }
    }
    cout << "PASS long chain, max sampled added edges " << mx << '\n';
}

int main() {
    solve();
}
