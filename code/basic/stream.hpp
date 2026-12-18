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

vector<string> split(const string &s, const string &d) {
    vector<string> a(1);
    if (d.empty()) {
        a.push_back(s);
        return a;
    }
    size_t l = 0;
    while (true) {
        size_t r = s.find(d, l);
        a.push_back(s.substr(l, r - l));
        if (r == string::npos) {
            break;
        }
        l = r + d.size();
    }
    return a;
}

vector<string> split(const string &s, char c, bool tail = false) {
    vector<string> a = split(s, string(1, c));
    if (!tail && a.back().empty()) {
        a.pop_back();
    }
    return a;
}

vector<string> words(const string &s) {
    istringstream in(s);
    vector<string> a(1);
    string t;
    while (in >> t) {
        a.push_back(t);
    }
    return a;
}

vector<ll> nums(string s, const string &d = "") {
    for (char &c : s) {
        if (d.find(c) != string::npos) {
            c = ' ';
        }
    }
    istringstream in(s);
    vector<ll> a(1);
    ll x;
    while (in >> x) {
        a.push_back(x);
    }
    return a;
}

bool parse(const string &s, ll &x) {
    istringstream in(s);
    ll y;
    if (!(in >> y)) {
        return false;
    }
    in >> ws;
    if (!in.eof()) {
        return false;
    }
    x = y;
    return true;
}

bool is_int(const string &s) {
    ll x;
    return parse(s, x);
}

vector<ll> split_int(const string &s, char c, bool tail = false) {
    vector<string> b = split(s, c, tail);
    vector<ll> a(1);
    for (int i = 1; i < int(b.size()); ++i) {
        ll x;
        if (!parse(b[i], x)) {
            throw invalid_argument("invalid integer");
        }
        a.push_back(x);
    }
    return a;
}

vector<ll> extract(const string &s, bool sign = true) {
    vector<ll> a(1);
    for (size_t i = 0; i < s.size(); ) {
        size_t j = i;
        if (sign && (s[j] == '+' || s[j] == '-')) {
            ++j;
        }
        if (j == s.size() || !isdigit((unsigned char)s[j])) {
            ++i;
            continue;
        }
        while (j < s.size() && isdigit((unsigned char)s[j])) {
            ++j;
        }
        a.push_back(stoll(s.substr(i, j - i)));
        i = j;
    }
    return a;
}
