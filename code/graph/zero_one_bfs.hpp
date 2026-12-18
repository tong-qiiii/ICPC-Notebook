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

const ll INF = 1LL << 60;
int n;
vector<vector<pair<int, int>>> g;
vector<ll> dis;

void zeroOneBFS(int s) {
    dis.assign(n + 1, INF);
    if (n == 0) {
        return;
    }
    deque<pair<ll, int>> q;
    dis[s] = 0;
    q.push_front({0, s});
    while (!q.empty()) {
        auto [d, u] = q.front();
        q.pop_front();
        if (d != dis[u]) {
            continue;
        }
        for (auto [v, w] : g[u]) {
            if (d + w < dis[v]) {
                dis[v] = d + w;
                if (w == 0) {
                    q.push_front({dis[v], v});
                } else {
                    q.push_back({dis[v], v});
                }
            }
        }
    }
}
