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

string gen = "./gen", sol = "./sol", brute = "./brute";

bool stress(ull n = 0) {
    ull i = 0;
    do {
        ++i;
        string cmd = "( " + gen + " " + to_string(i) + " > data.in ) && "
                   + "( " + sol + " < data.in > sol.out ) && "
                   + "( " + brute + " < data.in > brute.out ) && diff -bB sol.out brute.out";
        if (system(cmd.c_str())) {
            cerr << "FAIL seed=" << i << '\n';
            return false;
        }
        cerr << "AC " << i << '\n';
    } while (!n || i < n);
    return true;
}
