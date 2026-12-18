struct LinearBasis {
    static constexpr int B = 31;
    vector<int> b, pos;

    LinearBasis() : b(B + 1), pos(B + 1) {}

    void insert(int x, int id) {
        for (int i = B; i >= 1; i--) {
            if ((x >> (i - 1) & 1) == 0) {
                continue;
            }
            if (b[i] == 0) {
                b[i] = x;
                pos[i] = id;
                return;
            }
            if (pos[i] < id) {
                swap(b[i], x);
                swap(pos[i], id);
            }
            x ^= b[i];
        }
    }

    int query(int l) const {
        int ans = 0;
        for (int i = B; i >= 1; i--) {
            if (pos[i] >= l) {
                ans = max(ans, ans ^ b[i]);
            }
        }
        return ans;
    }
};
