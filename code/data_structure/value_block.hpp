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

struct ValueBlock {
    int n, len, m, tot;
    vector<int> cnt, sum, bel, L, R;

    ValueBlock(int n = 0)
        : n(n), len((int)sqrt(n) + 1), m((n + len - 1) / len), tot(0),
          cnt(n + 1), sum(m + 1), bel(n + 1), L(m + 1), R(m + 1) {
        for (int b = 1; b <= m; b++) {
            L[b] = (b - 1) * len + 1;
            R[b] = min(n, b * len);
            for (int x = L[b]; x <= R[b]; x++) {
                bel[x] = b;
            }
        }
    }

    void add(int x, int v) {
        cnt[x] += v;
        sum[bel[x]] += v;
        tot += v;
    }

    int count_le(int x) {
        if (x <= 0) {
            return 0;
        }
        if (x >= n) {
            return tot;
        }
        int b = bel[x], ans = 0;
        for (int i = 1; i < b; i++) {
            ans += sum[i];
        }
        for (int i = L[b]; i <= x; i++) {
            ans += cnt[i];
        }
        return ans;
    }

    int count_lt(int x) {
        return count_le(max(x, 1) - 1);
    }

    int kth(int k) {
        if (k <= 0 || k > tot) {
            return -1;
        }
        int b = 1;
        while (k > sum[b]) {
            k -= sum[b];
            b++;
        }
        int x = L[b];
        while (k > cnt[x]) {
            k -= cnt[x];
            x++;
        }
        return x;
    }

    int prev(int x) {
        return kth(count_lt(x));
    }

    int next(int x) {
        int k = count_le(x);
        if (k == tot) {
            return -1;
        }
        return kth(k + 1);
    }
};
