struct Seg {
    int n, m;
    vector<ll> sum, tag;

    Seg(const vector<ll> &a = {}) : n(0), m(1), sum(), tag() {
        build(a);
    }

    void build(const vector<ll> &a) {
        n = max(0, (int)a.size() - 1);
        m = 1;
        while (m < n + 2) {
            m <<= 1;
        }
        sum.assign(2 * m, 0);
        tag.assign(2 * m, 0);
        for (int i = 1; i < (int)a.size(); i++) {
            sum[m + i] = a[i];
        }
        for (int p = m - 1; p >= 1; p--) {
            sum[p] = sum[p * 2] + sum[p * 2 + 1];
        }
    }

    void add(int l, int r, ll v) {
        if (l > r) {
            return;
        }
        l += m - 1;
        r += m + 1;
        int k = 1, nl = 0, nr = 0;
        for (; (l ^ r) > 1; l >>= 1, r >>= 1, k <<= 1) {
            sum[l] += v * nl;
            sum[r] += v * nr;
            if (!(l & 1)) {
                sum[l ^ 1] += v * k;
                tag[l ^ 1] += v;
                nl += k;
            }
            if (r & 1) {
                sum[r ^ 1] += v * k;
                tag[r ^ 1] += v;
                nr += k;
            }
        }
        for (; l > 0; l >>= 1, r >>= 1) {
            sum[l] += v * nl;
            sum[r] += v * nr;
        }
    }

    ll query(int l, int r) const {
        if (l > r) {
            return 0;
        }
        l += m - 1;
        r += m + 1;
        ll ans = 0;
        int k = 1, nl = 0, nr = 0;
        for (; (l ^ r) > 1; l >>= 1, r >>= 1, k <<= 1) {
            ans += tag[l] * nl;
            ans += tag[r] * nr;
            if (!(l & 1)) {
                ans += sum[l ^ 1];
                nl += k;
            }
            if (r & 1) {
                ans += sum[r ^ 1];
                nr += k;
            }
        }
        for (; l > 0; l >>= 1, r >>= 1) {
            ans += tag[l] * nl;
            ans += tag[r] * nr;
        }
        return ans;
    }
};
