#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
using namespace std;
using ll = long long;
#include "code/data_structure/segment_tree_point.hpp"
void solve() {
    using Info = Seg::Info;
    mt19937 gen(20261016);
    Seg seg(vector<ll>{0, 1, 2, 3});
    assert(seg.query(1, 3).sum == 6);
    {
        Seg seg;
        for (int n = 1; n <= 45; n++)
        {
            vector<ll> a(n + 1);
            seg.build(a);
            for (int j = 0; j < 300; j++)
            {
                int l = gen() % n + 1, r = gen() % n + 1;
                if (l > r)
                {
                    swap(l, r);
                }
                ll v = int(gen() % 31) - 15;
                if (gen() % 2)
                {
                    seg.modify(l, Info(v));
                    a[l] = v;
                }
                else
                {
                    assert(seg.query(l, r).sum ==
                           accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
                }
            }
        }
    }
    cout << "PASS segment_tree_point\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
