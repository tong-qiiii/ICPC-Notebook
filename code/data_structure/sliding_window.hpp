int n, k;
vector<ll> a, mn, mx;
vector<int> q1, q2;

void window() {
    mn.assign(1, 0);
    mx.assign(1, 0);
    q1.clear();
    q2.clear();
    if (k <= 0 || k > n) {
        return;
    }
    q1.resize(n + 1);
    q2.resize(n + 1);
    int h1 = 1, t1 = 0, h2 = 1, t2 = 0;
    for (int i = 1; i <= n; i++) {
        while (h1 <= t1 && q1[h1] <= i - k) {
            h1++;
        }
        while (h2 <= t2 && q2[h2] <= i - k) {
            h2++;
        }
        while (h1 <= t1 && a[q1[t1]] >= a[i]) {
            t1--;
        }
        while (h2 <= t2 && a[q2[t2]] <= a[i]) {
            t2--;
        }
        q1[++t1] = i;
        q2[++t2] = i;
        if (i >= k) {
            mn.push_back(a[q1[h1]]);
            mx.push_back(a[q2[h2]]);
        }
    }
}
