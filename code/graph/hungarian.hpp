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

const i128 INF = (i128)1 << 120;
int n, m;
i128 ans;
vector<vector<ll>> a;
vector<i128> lu, lv, dis;
vector<int> p, way, vis, match;

i128 hungarian() {
    lu.assign(n + 1, 0);
    lv.assign(m + 1, 0);
    dis.assign(m + 1, INF);
    p.assign(m + 1, 0);
    way.assign(m + 1, 0);
    vis.assign(m + 1, 0);
    match.assign(n + 1, 0);
    ans = 0;
    for (int i = 1; i <= n; ++i) {
        p[0] = i;
        int j = 0;
        fill(dis.begin(), dis.end(), INF);
        fill(vis.begin(), vis.end(), 0);
        do {
            vis[j] = 1;
            int u = p[j], k = 0;
            i128 d = INF;
            for (int v = 1; v <= m; ++v) {
                if (!vis[v]) {
                    i128 c = (i128)a[u][v] - lu[u] - lv[v];
                    if (c < dis[v]) {
                        dis[v] = c;
                        way[v] = j;
                    }
                    if (dis[v] < d) {
                        d = dis[v];
                        k = v;
                    }
                }
            }
            for (int v = 0; v <= m; ++v) {
                if (vis[v]) {
                    lu[p[v]] += d;
                    lv[v] -= d;
                } else {
                    dis[v] -= d;
                }
            }
            j = k;
        } while (p[j] != 0);
        do {
            int k = way[j];
            p[j] = p[k];
            j = k;
        } while (j != 0);
    }
    for (int v = 1; v <= m; ++v) {
        if (p[v] != 0) {
            match[p[v]] = v;
        }
    }
    for (int u = 1; u <= n; ++u) {
        ans += a[u][match[u]];
    }
    return ans;
}
