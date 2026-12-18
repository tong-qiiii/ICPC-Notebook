int n;
vector<ll> a;
vector<int> l, r, st;

void nearest_smaller() {
    l.assign(n + 1, 0);
    r.assign(n + 1, 0);
    st.assign(n + 1, 0);
    int t = 0;
    for (int i = 1; i <= n; i++) {
        while (t > 0 && a[st[t]] >= a[i]) {
            t--;
        }
        l[i] = st[t];
        st[++t] = i;
    }
    t = 0;
    for (int i = n; i >= 1; i--) {
        while (t > 0 && a[st[t]] >= a[i]) {
            t--;
        }
        r[i] = st[t];
        st[++t] = i;
    }
}
