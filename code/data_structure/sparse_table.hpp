struct STMax {
    int n;
    vector<int> lg;
    vector<vector<ll>> st;

    STMax(const vector<ll> &a = {}) : n(0), lg(), st() {
        build(a);
    }

    void build(const vector<ll> &a) {
        n = max(0, (int)a.size() - 1);
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) {
            lg[i] = lg[i / 2] + 1;
        }
        st.assign(lg[n] + 1, vector<ll>(n + 1));
        for (int i = 1; i <= n; i++) {
            st[0][i] = a[i];
        }
        for (int k = 1; k <= lg[n]; k++) {
            for (int i = 1; i <= n - (1 << k) + 1; i++) {
                st[k][i] = max(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
            }
        }
    }

    ll query(int l, int r) const {
        int k = lg[r - l + 1];
        return max(st[k][l], st[k][r - (1 << k) + 1]);
    }
};
