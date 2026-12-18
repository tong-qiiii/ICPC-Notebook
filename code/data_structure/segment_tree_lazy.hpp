struct Seg {
    struct Tag {
        ll add;

        Tag(ll add = 0) : add(add) {}

        void apply(const Tag &t) {
            add += t.add;
        }
    };

    struct Info {
        ll sum;
        int len;

        Info(ll sum = 0, int len = 0) : sum(sum), len(len) {}

        void apply(const Tag &t) {
            sum += t.add * len;
        }

        Info operator+(const Info &b) const {
            return Info(sum + b.sum, len + b.len);
        }
    };

    int n;
    vector<Info> info;
    vector<Tag> tag;

    Seg(const vector<ll> &a = {}) : n(0), info(), tag() {
        build(a);
    }

    void pull(int p) {
        info[p] = info[p * 2] + info[p * 2 + 1];
    }

    void apply(int p, const Tag &t) {
        info[p].apply(t);
        tag[p].apply(t);
    }

    void push(int p) {
        apply(p * 2, tag[p]);
        apply(p * 2 + 1, tag[p]);
        tag[p] = Tag();
    }

    void build(int p, int l, int r, const vector<ll> &a) {
        if (l == r) {
            info[p] = Info(a[l], 1);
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
        tag.assign(4 * n + 4, Tag());
        if (n > 0) {
            build(1, 1, n, a);
        }
    }

    void modify(int p, int l, int r, int L, int R, const Tag &t) {
        if (L <= l && r <= R) {
            apply(p, t);
            return;
        }
        push(p);
        int m = l + (r - l) / 2;
        if (L <= m) {
            modify(p * 2, l, m, L, R, t);
        }
        if (R > m) {
            modify(p * 2 + 1, m + 1, r, L, R, t);
        }
        pull(p);
    }

    void modify(int l, int r, const Tag &t) {
        if (n > 0 && l <= r) {
            modify(1, 1, n, l, r, t);
        }
    }

    Info query(int p, int l, int r, int L, int R) {
        if (L <= l && r <= R) {
            return info[p];
        }
        push(p);
        int m = l + (r - l) / 2;
        Info ans;
        if (L <= m) {
            ans = ans + query(p * 2, l, m, L, R);
        }
        if (R > m) {
            ans = ans + query(p * 2 + 1, m + 1, r, L, R);
        }
        return ans;
    }

    Info query(int l, int r) {
        if (n == 0 || l > r) {
            return Info();
        }
        return query(1, 1, n, l, r);
    }
};
