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

int min_rotation() {
    if (!n) {
        return 0;
    }
    int i = 1, j = 2, k = 0;
    while (i <= n && j <= n && k < n) {
        unsigned char a = s[(i + k - 1) % n + 1];
        unsigned char b = s[(j + k - 1) % n + 1];
        if (a == b) {
            k++;
            continue;
        }
        if (a > b) {
            i += k + 1;
            if (i == j) {
                i++;
            }
        } else {
            j += k + 1;
            if (i == j) {
                j++;
            }
        }
        k = 0;
    }
    return min(i, j);
}
