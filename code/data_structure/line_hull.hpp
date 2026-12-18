struct LineHull {
    struct Line {
        ll k, b;

        Line(ll k = 0, ll b = 0) : k(k), b(b) {}

        i128 get(ll x) const {
            return (i128)k * x + b;
        }
    };

    vector<Line> h;
    int p;

    LineHull() : h(1), p(1) {}

    void clear() {
        h.resize(1);
        p = 1;
    }

    bool bad(const Line &a, const Line &b, const Line &c) const {
        return ((i128)a.b - b.b) * ((i128)c.k - b.k) >= ((i128)b.b - c.b) * ((i128)b.k - a.k);
    }

    void add_line(ll k, ll b) {
        Line c(k, b);
        if (h.size() > 1 && h.back().k == k) {
            if (h.back().b >= b) {
                return;
            }
            h.pop_back();
        }
        while (h.size() > 2 && bad(h[h.size() - 2], h.back(), c)) {
            h.pop_back();
        }
        h.push_back(c);
        p = min(p, (int)h.size() - 1);
    }

    ll query(ll x) const {
        int n = (int)h.size() - 1;
        if (n == 0) {
            return LLONG_MIN;
        }
        int l = 1, r = n;
        while (l < r) {
            int m = l + (r - l) / 2;
            if (h[m].get(x) <= h[m + 1].get(x)) {
                l = m + 1;
            } else {
                r = m;
            }
        }
        return h[l].get(x);
    }

    ll query_mono(ll x) {
        int n = (int)h.size() - 1;
        if (n == 0) {
            return LLONG_MIN;
        }
        while (p < n && h[p].get(x) <= h[p + 1].get(x)) {
            p++;
        }
        return h[p].get(x);
    }
};
