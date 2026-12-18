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

struct ForwardStar {
    struct Edge {
        int to, nxt;
        ll w;
    };

    int n;
    vector<int> head;
    vector<Edge> e;

    ForwardStar(int n = 0, int m = 0) : n(n), head(n + 1), e(1) {
        e.reserve(m + 1);
    }

    void init(int n, int m = 0) {
        this->n = n;
        head.assign(n + 1, 0);
        e.resize(1);
        e.reserve(m + 1);
    }

    int add(int u, int v, ll w = 1) {
        int id = e.size();
        e.push_back({v, head[u], w});
        head[u] = id;
        return id;
    }
};
