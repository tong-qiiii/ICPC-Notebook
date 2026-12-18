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

bool eq;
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
        return (!lim || eq) && accept(st, started);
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

i128 digit_count(string x, int s, int init, bool include = true) {
    dig.assign(1, 0);
    for (char c : x) {
        dig.push_back(c - '0');
    }
    memo.assign(dig.size(), vector<i128>(s + 1, -1));
    eq = include;
    return digit_dfs(1, init, true, false);
}

string digit_norm(string x) {
    auto pos = x.find_first_not_of('0');
    if (pos == string::npos) {
        return "0";
    }
    return x.substr(pos);
}

i128 digit_query(string l, string r, int s, int init) {
    l = digit_norm(l);
    r = digit_norm(r);
    if (l.size() > r.size() || (l.size() == r.size() && l > r)) {
        return 0;
    }
    return digit_count(r, s, init) - digit_count(l, s, init, false);
}
