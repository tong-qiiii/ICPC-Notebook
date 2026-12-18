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

int n, m;
vector<int> sa, rk, tmp, id, cnt;

void sort_sa() {
    cnt.assign(m + 1, 0);
    for (int i = 1; i <= n; i++) {
        cnt[rk[i]]++;
    }
    for (int i = 1; i <= m; i++) {
        cnt[i] += cnt[i - 1];
    }
    for (int i = n; i >= 1; i--) {
        sa[cnt[rk[id[i]]]--] = id[i];
    }
}

void build_sa(string s) {
    n = s.size();
    m = 256;
    s = " " + s;
    sa.assign(n + 1, 0);
    id.assign(n + 1, 0);
    rk.assign(2 * n + 1, 0);
    tmp.assign(2 * n + 1, 0);
    for (int i = 1; i <= n; i++) {
        rk[i] = (unsigned char)s[i] + 1;
        id[i] = i;
    }
    sort_sa();
    for (int k = 1; k <= n; k *= 2) {
        int p = 0;
        for (int i = n - k + 1; i <= n; i++) {
            id[++p] = i;
        }
        for (int i = 1; i <= n; i++) {
            if (sa[i] > k) {
                id[++p] = sa[i] - k;
            }
        }
        sort_sa();
        swap(rk, tmp);
        m = 0;
        for (int i = 1; i <= n; i++) {
            int u = sa[i], v = sa[i - 1];
            if (tmp[u] != tmp[v] || tmp[u + k] != tmp[v + k]) {
                m++;
            }
            rk[u] = m;
        }
        if (m == n) {
            break;
        }
    }
}
