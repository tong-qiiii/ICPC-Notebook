#include <cassert>
#include <utility>
#include <vector>
using namespace std;

#include "../../code/tree/unicyclic.hpp"

void solve() {
    Unicyclic t(5);
    t.add(1, 2);
    t.add(2, 3);
    t.add(3, 1);
    t.add(3, 4);
    t.add(4, 5);
    t.work();

    vector<int> out(6), in(6);
    for (int id = 1; id < int(t.ans.size()); id++) {
        auto [u, v] = t.ans[id];
        out[u]++;
        in[v]++;
    }
    for (int u = 1; u <= 5; u++) {
        assert(out[u] == 1);
    }
    assert(t.cyc.size() == 2);
    assert(t.cyc[1].size() == 4);
    assert(t.edge[1].size() == 4);

    t.work(true);
    fill(out.begin(), out.end(), 0);
    fill(in.begin(), in.end(), 0);
    for (int id = 1; id < int(t.ans.size()); id++) {
        auto [u, v] = t.ans[id];
        out[u]++;
        in[v]++;
    }
    for (int u = 1; u <= 5; u++) {
        assert(in[u] == 1);
    }
}

int main() {
    solve();
}
