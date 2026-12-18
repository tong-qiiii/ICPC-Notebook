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

vector<int> dig;
vector<vector<i128>> memo;

// 示例：数位和是 3 的倍数，状态 st = 数位和 % 3 + 1。
int next_state(int st, int d, bool started) {
    return (st - 1 + d) % 3 + 1;
}

bool accept(int st, bool started) {
    return st == 1;
}

i128 digit_dfs(int pos, int st, bool lim, bool started) {
    if (pos == (int)dig.size()) {
        return accept(st, started);
    }
    if (!lim && started && memo[pos][st] != -1) {
        return memo[pos][st];
    }
    int up = 9;
    if (lim) {
        up = dig[pos];
    }
    i128 ans = 0;
    for (int d = 0; d <= up; d++) {
        int ns = st;
        if (started || d != 0) {
            ns = next_state(st, d, started);
        }
        if (ns != -1) {
            ans += digit_dfs(pos + 1, ns, lim && d == dig[pos], started || d != 0);
        }
    }
    if (!lim && started) {
        memo[pos][st] = ans;
    }
    return ans;
}

i128 digit_count(ll x, int s, int init) {
    if (x < 0) {
        return 0;
    }
    dig.assign(1, 0);
    do {
        dig.push_back(x % 10);
        x /= 10;
    } while (x != 0);
    reverse(dig.begin() + 1, dig.end());
    memo.assign(dig.size(), vector<i128>(s + 1, -1));
    return digit_dfs(1, init, true, false);
}

i128 digit_query(ll l, ll r, int s, int init) {
    if (l > r) {
        return 0;
    }
    if (l <= 0) {
        return digit_count(r, s, init);
    }
    return digit_count(r, s, init) - digit_count(l - 1, s, init);
}
