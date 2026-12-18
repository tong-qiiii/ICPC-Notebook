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

const int S = 1 << 20;
unsigned char buf[S + 1];
int p = 0, len = 0;
FILE *in = stdin;

void init(FILE *f = stdin) {
    in = f;
    p = len = 0;
}

int gc() {
    if (p == len) {
        len = fread(buf + 1, 1, S, in);
        p = 0;
        if (!len) {
            return EOF;
        }
    }
    return buf[++p];
}

template <class T>
bool read(T &x) {
    static_assert(numeric_limits<T>::is_integer && sizeof(T) <= 8);
    int c = gc();
    while (c != EOF && isspace(c)) {
        c = gc();
    }
    if (c == EOF) {
        return false;
    }
    bool neg = false;
    if (c == '+' || c == '-') {
        neg = c == '-';
        c = gc();
    }
    bool ok = c >= '0' && c <= '9';
    i128 v = 0, lim = numeric_limits<T>::max();
    if (neg) {
        lim = -i128(numeric_limits<T>::lowest());
        if (!numeric_limits<T>::is_signed) {
            ok = false;
        }
    }
    while (c != EOF && !isspace(c)) {
        if (c < '0' || c > '9') {
            ok = false;
        } else if (v <= lim) {
            v = v * 10 + c - '0';
        }
        c = gc();
    }
    if (!ok || v > lim) {
        return false;
    }
    if (neg) {
        v = -v;
    }
    x = v;
    return true;
}

bool read(string &s) {
    int c = gc();
    while (c != EOF && isspace(c)) {
        c = gc();
    }
    if (c == EOF) {
        return false;
    }
    s.clear();
    while (c != EOF && !isspace(c)) {
        s += char(c);
        c = gc();
    }
    return true;
}
