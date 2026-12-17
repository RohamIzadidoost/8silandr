// Sparse Table (Idempotent Range Queries: min / max / gcd) | Build: O(N log N), Query: O(1)
// - 0-indexed [l, r]. Change `min` in f() to `max` or `gcd` as needed.
// - LOG = 20 covers N <= 1e6 (never shift `1 << i` with i >= 31 -> signed overflow UB).
const int N = 2e5 + 5, LOG = 20;
ll st[LOG][N];

ll f(ll a, ll b) { return min(a, b); }

void build_st(const vector<ll> &a) {
    int n = a.size();
    for (int i = 0; i < n; i++) st[0][i] = a[i];
    for (int k = 1; k < LOG; k++)
        for (int i = 0; i + (1 << k) <= n; i++)
            st[k][i] = f(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
}

ll query_st(int l, int r) {
    int k = __lg(r - l + 1);
    return f(st[k][l], st[k][r - (1 << k) + 1]);
}
