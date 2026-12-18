struct Seg {
    struct Info {
        static constexpr ll INF = 1LL << 60;
        ll sum, mn, mx, mn2, mx2;
        int len, nmn, nmx;

        Info(ll v = 0, int len = 0) : sum(0), mn(INF), mx(-INF), mn2(INF), mx2(-INF), len(len), nmn(0), nmx(0) {
            if (len > 0) {
                sum = (i128)v * len;
                mn = mx = v;
                nmn = nmx = len;
            }
        }

        Info operator+(const Info &b) const {
            if (len == 0) {
                return b;
            }
            if (b.len == 0) {
                return *this;
            }
            Info c;
            c.sum = sum + b.sum;
            c.len = len + b.len;
            c.mn = min(mn, b.mn);
            c.mx = max(mx, b.mx);
            if (mn == b.mn) {
                c.nmn = nmn + b.nmn;
                c.mn2 = min(mn2, b.mn2);
            } else if (mn < b.mn) {
                c.nmn = nmn;
                c.mn2 = min(mn2, b.mn);
            } else {
                c.nmn = b.nmn;
                c.mn2 = min(mn, b.mn2);
            }
            if (mx == b.mx) {
                c.nmx = nmx + b.nmx;
                c.mx2 = max(mx2, b.mx2);
            } else if (mx > b.mx) {
                c.nmx = nmx;
                c.mx2 = max(mx2, b.mx);
            } else {
                c.nmx = b.nmx;
                c.mx2 = max(mx, b.mx2);
            }
            return c;
        }

        bool apply(ll v, int op) {
            if (len == 0) {
                return true;
            }
            if (op == 0) {
                sum = (i128)sum + (i128)v * len;
                mn += v;
                mx += v;
                if (mn2 != INF) {
                    mn2 += v;
                }
                if (mx2 != -INF) {
                    mx2 += v;
                }
                return true;
            }
            if (op == 1) {
                if (mx <= v) {
                    return true;
                }
                if (mx2 >= v) {
                    return false;
                }
                sum = (i128)sum + ((i128)v - mx) * nmx;
                if (mn == mx) {
                    mn = v;
                } else if (mn2 == mx) {
                    mn2 = v;
                }
                mx = v;
                return true;
            }
            if (mn >= v) {
                return true;
            }
            if (mn2 <= v) {
                return false;
            }
            sum = (i128)sum + ((i128)v - mn) * nmn;
            if (mx == mn) {
                mx = v;
            } else if (mx2 == mn) {
                mx2 = v;
            }
            mn = v;
            return true;
        }
    };

    int n;
    vector<Info> info;
    vector<ll> tag;

    Seg(const vector<ll> &a = {}) : n(0), info(), tag() {
        build(a);
    }

    void pull(int p) {
        info[p] = info[p * 2] + info[p * 2 + 1];
    }

    bool apply(int p, ll v, int op) {
        if (!info[p].apply(v, op)) {
            return false;
        }
        if (op == 0) {
            tag[p] += v;
        }
        return true;
    }

    void push(int p) {
        for (int u = p * 2; u <= p * 2 + 1; u++) {
            apply(u, tag[p], 0);
            apply(u, info[p].mx, 1);
            apply(u, info[p].mn, 2);
        }
        tag[p] = 0;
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
        tag.assign(4 * n + 4, 0);
        if (n > 0) {
            build(1, 1, n, a);
        }
    }

    void modify(int p, int l, int r, int L, int R, ll v, int op) {
        if (op == 0 && v == 0) {
            return;
        }
        if (op == 1 && info[p].mx <= v) {
            return;
        }
        if (op == 2 && info[p].mn >= v) {
            return;
        }
        if (L <= l && r <= R && apply(p, v, op)) {
            return;
        }
        push(p);
        int m = l + (r - l) / 2;
        if (L <= m) {
            modify(p * 2, l, m, L, R, v, op);
        }
        if (R > m) {
            modify(p * 2 + 1, m + 1, r, L, R, v, op);
        }
        pull(p);
    }

    void modify(int l, int r, ll v, int op) {
        if (n > 0 && l <= r) {
            modify(1, 1, n, l, r, v, op);
        }
    }

    void add(int l, int r, ll v) {
        modify(l, r, v, 0);
    }

    void chmin(int l, int r, ll v) {
        modify(l, r, v, 1);
    }

    void chmax(int l, int r, ll v) {
        modify(l, r, v, 2);
    }

    Info query(int p, int l, int r, int L, int R) {
        if (L <= l && r <= R) {
            return info[p];
        }
        push(p);
        int m = l + (r - l) / 2;
        if (R <= m) {
            return query(p * 2, l, m, L, R);
        }
        if (L > m) {
            return query(p * 2 + 1, m + 1, r, L, R);
        }
        return query(p * 2, l, m, L, R) + query(p * 2 + 1, m + 1, r, L, R);
    }

    Info query(int l, int r) {
        if (n == 0 || l > r) {
            return Info();
        }
        return query(1, 1, n, l, r);
    }
};
