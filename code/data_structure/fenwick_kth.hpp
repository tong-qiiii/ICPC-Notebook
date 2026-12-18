struct BITKth {
    int n;
    vector<ll> t;

    BITKth(int n = 0) : n(n), t(n + 1) {}

    void init(int m) {
        n = m;
        t.assign(n + 1, 0);
    }

    void add(int x, ll v) {
        for (ll i = x; i <= n; i += i & -i) {
            t[i] += v;
        }
    }

    ll sum(int x) const {
        ll s = 0;
        for (int i = x; i > 0; i -= i & -i) {
            s += t[i];
        }
        return s;
    }

    ll total() const {
        return sum(n);
    }

    int kth(ll k) const {
        if (k <= 0 || k > total()) {
            return 0;
        }
        int x = 0, d = 1;
        while (d <= n / 2) {
            d <<= 1;
        }
        for (; d > 0; d >>= 1) {
            int y = x + d;
            if (y <= n && t[y] < k) {
                x = y;
                k -= t[y];
            }
        }
        return x + 1;
    }
};
