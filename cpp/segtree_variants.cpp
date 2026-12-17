// chinese (iterative) segment tree, MAX. 1-based ids, get(l, r) = [l, r)
struct SegTree {
    int node[N << 1];
    inline void build () {               // reads a_1..a_n from cin
        for (int i = 0; i < n; i++)
            cin >> node[i + n];
        for (int i = n - 1; i > 0; i--)
            node[i] = max(node[i << 1], node[i << 1 | 1]);
    }
    inline void upd (int id, int val) {  // a[id] = val
        id += n - 1;
        node[id] = val;
        id >>= 1;
        while (id) {
            node[id] = max(node[id << 1], node[id << 1 | 1]);
            id >>= 1;
        }
    }
    inline int get (int l, int r) {      // max of a[l..r-1]; 0 if empty
        l += n - 1;
        r += n - 1;
        int ans = 0;
        while (l < r) {
            if (l & 1) ans = max(ans, node[l++]);
            if (r & 1) ans = max(ans, node[--r]);
            l >>= 1, r >>= 1;
        }
        return ans;
    }
};
// Any op works if it is associative; for non-commutative ops keep separate
// left/right accumulators.

//range update point query: a[i] = max(a[i], val) on [l, r), point get. 0-based
void upd1 (int l, int r, int val, int lx = 0, int rx = N, int x = 1) {
    if (lx >= l && rx <= r) {
        seg[x] = max(seg[x], val);       // plain "= val" only if vals only grow
        return;
    }
    int md = (lx + rx) >> 1;
    if (l < md) upd1(l, r, val, lx, md, x << 1);
    if (r > md) upd1(l, r, val, md, rx, x << 1 | 1);
}
int get (int id, int l = 0, int r = N, int x = 1) {   // max of tags on root path
    if (r - l == 1) return seg[x];
    int md = (l + r) >> 1;
    if (id < md) return max(get(id, l, md, x << 1), seg[x]);
    return max(get(id, md, r, x << 1 | 1), seg[x]);
}
// Range ADD + point query: tags add up -> seg[x] += val, get returns the sum.

//rmq (sparse table), 1-indexed a[1..m], O(1) max query. dp[i][j] = max a[i..i+2^j-1]
for (int i = 1; i <= m; i++) dp[i][0] = a[i];
for (int j = 1; j < LG; j++)
    for (int i = 1; i + (1 << j) <= m + 1; i++)
        dp[i][j] = max(dp[i][j - 1], dp[i + (1 << (j - 1))][j - 1]);

ll rmq (int l, int r) {             // max of a[l..r], inclusive
    if (l > r) swap(l, r);
    int x = r - l;
    if (x == 0) return a[r];
    x = 31 - __builtin_clz(x);
    return max(dp[l][x], dp[l + (r - l + 1) - (1LL << x)][x]);
}
// Only for idempotent ops (min, max, gcd, and, or). Sum: Disjoint Sparse Table.

// sqrt decomposition, 0-indexed: point update a[i] += x also does b[i / len] += x
int len = (int) sqrt (n + .0) + 1; // size of the block and the number of blocks
vector<int> b (len);
for (int i = 0; i < n; ++i)
    b[i / len] += a[i];
// query sum [l, r] in O(sqrt n)
int sum = 0;
int c_l = l / len, c_r = r / len;
if (c_l == c_r)
    for (int i = l; i <= r; ++i)
        sum += a[i];
else {
    for (int i = l; i <= (c_l + 1) * len - 1; i++)
        sum += a[i];
    for (int i = c_l + 1; i <= c_r - 1; ++i)
        sum += b[i];
    for (int i = c_r * len; i <= r; ++i)
        sum += a[i];
}
