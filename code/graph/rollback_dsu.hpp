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

struct RollbackDSU {
    struct Info {
        int siz = 1;
    };

    vector<int> fa;
    vector<Info> a;
    vector<pair<int, Info>> stk;

    RollbackDSU(int n = 0) : fa(n + 1), a(n + 1) {
        iota(fa.begin(), fa.end(), 0);
    }

    int find(int u) const {
        while (u != fa[u]) {
            u = fa[u];
        }
        return u;
    }

    bool same(int u, int v) const {
        return find(u) == find(v);
    }

    Info query(int u) const {
        return a[find(u)];
    }

    int size(int u) const {
        return query(u).siz;
    }

    bool merge(int u, int v) {
        u = find(u);
        v = find(v);
        if (a[u].siz < a[v].siz) {
            swap(u, v);
        }
        stk.emplace_back(v, a[u]);
        if (u == v) {
            return false;
        }
        fa[v] = u;
        a[u].siz += a[v].siz;
        return true;
    }

    int snapshot() const {
        return stk.size();
    }

    void rollback(int snap) {
        while (snap >= 0 && snapshot() > snap) {
            auto [v, old] = stk.back();
            stk.pop_back();
            a[fa[v]] = old;
            fa[v] = v;
        }
    }

    void undo() {
        rollback(snapshot() - 1);
    }
};
