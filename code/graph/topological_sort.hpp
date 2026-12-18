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

int n;
vector<vector<int>> g;
vector<int> deg, ans;

bool topo() {
    deg.assign(n + 1, 0);
    ans.assign(1, 0);
    queue<int> q;
    for (int u = 1; u <= n; ++u) {
        for (int v : g[u]) {
            ++deg[v];
        }
    }
    for (int u = 1; u <= n; ++u) {
        if (deg[u] == 0) {
            q.push(u);
        }
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        ans.push_back(u);
        for (int v : g[u]) {
            --deg[v];
            if (deg[v] == 0) {
                q.push(v);
            }
        }
    }
    if ((int)ans.size() != n + 1) {
        ans.resize(1);
        return false;
    }
    return true;
}
