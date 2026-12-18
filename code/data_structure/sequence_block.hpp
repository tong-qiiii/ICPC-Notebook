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

struct SeqBlock {
    int n, B, m;
    vector<ll> a, sum, tag;
    vector<int> bel, L, R;

    SeqBlock(vector<ll> a = {0})
        : n((int)a.size() - 1), B(max(1, (int)sqrt(n))),
          m((n + B - 1) / B), a(move(a)), sum(m + 1), tag(m + 1),
          bel(n + 1), L(m + 1), R(m + 1) {
        for (int k = 1; k <= m; k++) {
            L[k] = (k - 1) * B + 1;
            R[k] = min(n, k * B);
            for (int i = L[k]; i <= R[k]; i++) {
                bel[i] = k;
            }
            rebuild(k);
        }
    }

    void build(vector<ll> a) {
        *this = SeqBlock(move(a));
    }

    void push(int k) {
        for (int i = L[k]; i <= R[k]; i++) {
            a[i] += tag[k];
        }
        tag[k] = 0;
    }

    void rebuild(int k) {
        sum[k] = accumulate(a.begin() + L[k], a.begin() + R[k] + 1, 0LL);
        sum[k] += tag[k] * (R[k] - L[k] + 1);
    }

    void change(int p, ll v) {
        int k = bel[p];
        push(k);
        a[p] = v;
        rebuild(k);
    }

    void modify(int l, int r, ll v) {
        for (int k = bel[l]; k <= bel[r]; k++) {
            int x = max(l, L[k]);
            int y = min(r, R[k]);
            if (x == L[k] && y == R[k]) {
                tag[k] += v;
                sum[k] += v * (R[k] - L[k] + 1);
            } else {
                push(k);
                for (int i = x; i <= y; i++) {
                    a[i] += v;
                }
                rebuild(k);
            }
        }
    }

    ll query(int l, int r) const {
        ll ans = 0;
        for (int k = bel[l]; k <= bel[r]; k++) {
            int x = max(l, L[k]);
            int y = min(r, R[k]);
            if (x == L[k] && y == R[k]) {
                ans += sum[k];
            } else {
                for (int i = x; i <= y; i++) {
                    ans += a[i] + tag[k];
                }
            }
        }
        return ans;
    }
};
