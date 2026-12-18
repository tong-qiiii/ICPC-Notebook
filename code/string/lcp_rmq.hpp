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
string s;
vector<int> sa, rk, height, lg;
vector<vector<int>> st;

void build_sa() {
    for (int i = 1; i <= n; i++) {
        sa[i] = i;
        rk[i] = (unsigned char)s[i] + 1;
    }
    vector<int> a(n + 1), t(2 * n + 1);
    for (int k = 0, m = 256; k < n; k = max(1, k * 2)) {
        int p = 0;
        for (int i = n - k + 1; i <= n; i++) {
            a[++p] = i;
        }
        for (int i = 1; i <= n; i++) {
            if (sa[i] > k) {
                a[++p] = sa[i] - k;
            }
        }

        vector<int> c(m + 1);
        for (int i = 1; i <= n; i++) {
            c[rk[i]]++;
        }
        for (int i = 1; i <= m; i++) {
            c[i] += c[i - 1];
        }
        for (int i = n; i >= 1; i--) {
            sa[c[rk[a[i]]]--] = a[i];
        }

        t[sa[1]] = 1;
        for (int i = 2; i <= n; i++) {
            int u = sa[i - 1], v = sa[i];
            t[v] = t[u] + (rk[u] != rk[v] || rk[u + k] != rk[v + k]);
        }
        rk.swap(t);
        m = rk[sa[n]];
        if (m == n) {
            break;
        }
    }
}

void build(const string &str) {
    n = str.size();
    s = " " + str;
    sa.assign(n + 1, 0);
    rk.assign(2 * n + 1, 0);
    height.assign(n + 1, 0);
    lg.assign(n + 1, 0);
    build_sa();

    for (int i = 1, h = 0; i <= n; i++) {
        if (rk[i] == 1) {
            h = 0;
            continue;
        }
        int j = sa[rk[i] - 1];
        while (i + h <= n && j + h <= n && s[i + h] == s[j + h]) {
            h++;
        }
        height[rk[i]] = h;
        h = max(h - 1, 0);
    }

    for (int i = 2; i <= n; i++) {
        lg[i] = lg[i / 2] + 1;
    }
    st.assign(lg[n] + 2, height);
    for (int k = 1; k <= lg[n]; k++) {
        for (int i = 1; i + (1 << k) - 1 <= n; i++) {
            st[k + 1][i] = min(st[k][i], st[k][i + (1 << (k - 1))]);
        }
    }
}

int query(int i, int j) {
    if (i == j) {
        return n - i + 1;
    }
    int l = rk[i], r = rk[j];
    if (l > r) {
        swap(l, r);
    }
    l++;
    int k = lg[r - l + 1];
    return min(st[k + 1][l], st[k + 1][r - (1 << k) + 1]);
}
