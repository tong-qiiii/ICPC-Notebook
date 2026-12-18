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

using i128 = __int128;
using u128 = unsigned __int128;

istream &operator>>(istream &in, i128 &x) {
    string s;
    if (!(in >> s)) {
        return in;
    }
    bool neg = s[0] == '-';
    size_t i = s.size() > 1 && (neg || s[0] == '+');
    i128 v = 0, lim = -numeric_limits<i128>::max() - neg;
    for (; i < s.size(); ++i) {
        int d = s[i] - '0';
        if (d < 0 || d > 9 || v < (lim + d) / 10) {
            in.setstate(ios::failbit);
            return in;
        }
        v = v * 10 - d;
    }
    if (!neg) {
        v = -v;
    }
    x = v;
    return in;
}

ostream &operator<<(ostream &out, i128 x) {
    if (x / 10) {
        out << x / 10;
    } else if (x < 0) {
        out.put('-');
    }
    return out.put('0' + abs(int(x % 10)));
}
