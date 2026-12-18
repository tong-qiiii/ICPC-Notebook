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
i128 ans;
vector<vector<i128>> g, a;
vector<i128> dis;
vector<int> id, vis;

i128 stoer_wagner() {
    a = g;
    id.resize(n + 1);
    iota(id.begin(), id.end(), 0);
    dis.assign(n + 1, 0);
    vis.assign(n + 1, 0);
    if (n <= 1) {
        ans = 0;
        return ans;
    }
    ans = -1;
    for (int m = n; m > 1; --m) {
        fill(dis.begin(), dis.end(), 0);
        fill(vis.begin(), vis.end(), 0);
        int p = 0;
        for (int i = 1; i <= m; ++i) {
            int k = 0;
            for (int j = 1; j <= m; ++j) {
                if (!vis[id[j]] && (k == 0 || dis[id[j]] > dis[id[k]])) {
                    k = j;
                }
            }
            int u = id[k];
            vis[u] = 1;
            if (i == m) {
                if (ans == -1 || dis[u] < ans) {
                    ans = dis[u];
                }
                if (ans == 0) {
                    return ans;
                }
                for (int j = 1; j <= m; ++j) {
                    int v = id[j];
                    if (v != u && v != p) {
                        a[p][v] += a[u][v];
                        a[v][p] = a[p][v];
                    }
                }
                id[k] = id[m];
                break;
            }
            p = u;
            for (int j = 1; j <= m; ++j) {
                int v = id[j];
                if (!vis[v]) {
                    dis[v] += a[u][v];
                }
            }
        }
    }
    return ans;
}
