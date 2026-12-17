// Fenwick Tree (Binary Indexed Tree) | O(log N) per op, 1-indexed
// - Supports point add, prefix/range sum, and kth (lower_bound for non-negative values).
// - For prefix MAX instead of sum: replace `+=` with `= max(..., v)` and drop range/kth.
struct BIT {
    int n;
    vector<ll> t;
    BIT(int _n = 0) : n(_n), t(_n + 1, 0) {}
    void add(int i, ll v) { for (; i <= n; i += i & -i) t[i] += v; }
    ll sum(int i) const { ll s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
    ll range(int l, int r) const { return sum(r) - sum(l - 1); }
    int kth(ll k) const { // smallest idx with sum(idx) >= k (1-indexed k)
        int p = 0;
        for (int b = 1 << __lg(max(1, n)); b > 0; b >>= 1)
            if (p + b <= n && t[p + b] < k) k -= t[p += b];
        return p + 1;
    }
};
