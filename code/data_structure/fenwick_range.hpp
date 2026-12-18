struct BITRange {
    int n;
    vector<ll> t1, t2;

    BITRange(int n = 0) : n(n), t1(n + 1), t2(n + 1) {}

    void init(int m) {
        n = m;
        t1.assign(n + 1, 0);
        t2.assign(n + 1, 0);
    }

    void upd(int x, ll v) {
        for (ll i = x; i <= n; i += i & -i) {
            t1[i] += v;
            t2[i] += v * (x - 1);
        }
    }

    void add(int l, int r, ll v) {
        upd(l, v);
        if (r < n) {
            upd(r + 1, -v);
        }
    }

    ll sum(int x) const {
        ll s1 = 0, s2 = 0;
        for (int i = x; i > 0; i -= i & -i) {
            s1 += t1[i];
            s2 += t2[i];
        }
        return s1 * x - s2;
    }

    ll query(int l, int r) const {
        return sum(r) - sum(l - 1);
    }
};
