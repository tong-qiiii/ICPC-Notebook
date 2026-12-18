int n, rt;
vector<ll> a;
vector<int> ls, rs, st;

void cartesian_tree() {
    rt = 0;
    ls.assign(n + 1, 0);
    rs.assign(n + 1, 0);
    st.assign(n + 1, 0);
    int t = 0;
    for (int i = 1; i <= n; i++) {
        while (t > 0 && a[st[t]] > a[i]) {
            ls[i] = st[t];
            t--;
        }
        if (t > 0) {
            rs[st[t]] = i;
        }
        st[++t] = i;
    }
    if (t > 0) {
        rt = st[1];
    }
}
