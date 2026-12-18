struct Seg {
    static constexpr ll E = 0;
    int n, m;
    vector<ll> tr;

    Seg(const vector<ll> &a = {}) : n(0), m(1), tr() {
        build(a);
    }

    ll merge(ll a, ll b) const {
        return a + b;
    }

    void build(const vector<ll> &a) {
        n = max(0, (int)a.size() - 1);
        m = 1;
        while (m < n) {
            m <<= 1;
        }
        tr.assign(2 * m, E);
        for (int i = 1; i <= n; i++) {
            tr[m + i - 1] = a[i];
        }
        for (int p = m - 1; p >= 1; p--) {
            tr[p] = merge(tr[p * 2], tr[p * 2 + 1]);
        }
    }

    void modify(int p, ll v) {
        p += m - 1;
        tr[p] = v;
        while (p > 1) {
            p >>= 1;
            tr[p] = merge(tr[p * 2], tr[p * 2 + 1]);
        }
    }

    ll query(int l, int r) const {
        if (l > r) {
            return E;
        }
        l += m - 1;
        r += m;
        ll x = E, y = E;
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) {
                x = merge(x, tr[l++]);
            }
            if (r & 1) {
                y = merge(tr[--r], y);
            }
        }
        return merge(x, y);
    }
};
