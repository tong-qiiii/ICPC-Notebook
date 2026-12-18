struct Seg {
    struct Info {
        ll sum;

        Info(ll sum = 0) : sum(sum) {}

        Info operator+(const Info &b) const {
            return Info(sum + b.sum);
        }
    };

    int n;
    vector<Info> info;

    Seg(const vector<ll> &a = {}) : n(0), info() {
        build(a);
    }

    void pull(int p) {
        info[p] = info[p * 2] + info[p * 2 + 1];
    }

    void build(int p, int l, int r, const vector<ll> &a) {
        if (l == r) {
            info[p] = Info(a[l]);
            return;
        }
        int m = l + (r - l) / 2;
        build(p * 2, l, m, a);
        build(p * 2 + 1, m + 1, r, a);
        pull(p);
    }

    void build(const vector<ll> &a) {
        n = max(0, (int)a.size() - 1);
        info.assign(4 * n + 4, Info());
        if (n > 0) {
            build(1, 1, n, a);
        }
    }

    void modify(int p, int l, int r, int x, const Info &v) {
        if (l == r) {
            info[p] = v;
            return;
        }
        int m = l + (r - l) / 2;
        if (x <= m) {
            modify(p * 2, l, m, x, v);
        } else {
            modify(p * 2 + 1, m + 1, r, x, v);
        }
        pull(p);
    }

    void modify(int x, const Info &v) {
        modify(1, 1, n, x, v);
    }

    Info query(int p, int l, int r, int L, int R) const {
        if (L <= l && r <= R) {
            return info[p];
        }
        int m = l + (r - l) / 2;
        if (R <= m) {
            return query(p * 2, l, m, L, R);
        }
        if (L > m) {
            return query(p * 2 + 1, m + 1, r, L, R);
        }
        return query(p * 2, l, m, L, R) + query(p * 2 + 1, m + 1, r, L, R);
    }

    Info query(int l, int r) const {
        if (n == 0 || l > r) {
            return Info();
        }
        return query(1, 1, n, l, r);
    }
};
