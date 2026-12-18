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

struct HopcroftKarp {
    int nL, nR;
    vector<vector<int>> g;
    vector<int> matchL, matchR, dis, cur;

    HopcroftKarp(int nL, int nR)
        : nL(nL), nR(nR), g(nL + 1, vector<int>(1)), matchL(nL + 1),
          matchR(nR + 1), dis(nL + 1), cur(nL + 1) {}

    void add(int u, int v) {
        g[u].push_back(v);
    }

    bool bfs() {
        fill(dis.begin(), dis.end(), -1);
        fill(cur.begin(), cur.end(), 1);
        queue<int> q;
        for (int u = 1; u <= nL; u++) {
            if (!matchL[u]) {
                dis[u] = 0;
                q.push(u);
            }
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (!u) {
                return true;
            }
            for (int i = 1; i < (int)g[u].size(); i++) {
                int v = g[u][i], w = matchR[v];
                if (dis[w] == -1) {
                    dis[w] = dis[u] + 1;
                    q.push(w);
                }
            }
        }
        return false;
    }

    bool dfs(int u) {
        if (!u) {
            return true;
        }
        for (int &i = cur[u]; i < (int)g[u].size(); i++) {
            int v = g[u][i], w = matchR[v];
            if (dis[w] == dis[u] + 1 && dfs(w)) {
                matchL[u] = v;
                matchR[v] = u;
                return true;
            }
        }
        return false;
    }

    int work() {
        fill(matchL.begin(), matchL.end(), 0);
        fill(matchR.begin(), matchR.end(), 0);
        int ans = 0;
        while (bfs()) {
            for (int u = 1; u <= nL; u++) {
                ans += !matchL[u] && dfs(u);
            }
        }
        return ans;
    }

    pair<vector<int>, vector<int>> cover() {
        bfs();
        vector<int> l, r;
        for (int u = 1; u <= nL; u++) {
            if (dis[u] == -1) {
                l.push_back(u);
            }
        }
        for (int v = 1; v <= nR; v++) {
            if (dis[matchR[v]] != -1) {
                r.push_back(v);
            }
        }
        return {l, r};
    }
};
