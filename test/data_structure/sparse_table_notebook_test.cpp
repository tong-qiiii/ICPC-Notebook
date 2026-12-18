#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>
using namespace std;
using ll = long long;
#include "code/data_structure/sparse_table.hpp"
void solve() {
    mt19937 gen(20261016);
    STMax st(vector<ll>{0, -3, -1, -2});
    assert(st.query(1, 3) == -1);
    {
        STMax st;
        for (int n = 1; n < 60; n++)
        {
            vector<ll> a(n + 1);
            for (int i = 1; i <= n; i++)
            {
                a[i] = int(gen() % 31) - 15;
            }
            st.build(a);
            for (int l = 1; l <= n; l++)
            {
                for (int r = l; r <= n; r++)
                {
                    assert(st.query(l, r) ==
                           *max_element(a.begin() + l, a.begin() + r + 1));
                }
            }
        }
    }
    cout << "PASS sparse_table\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
