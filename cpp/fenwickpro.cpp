// ll fen[2][maxn]; 1-indexed, positions 1..n
inline void add(int ind, int i, ll v) {
    for (; i <= n; i += i & -i)
        fen[ind][i] += v;
}

// Adds x to all elements in [l, r] (1-based)
inline void ADD(int l, int r, ll x) {
    add(0, l, x);
    add(0, r + 1, -x);
    add(1, l, x * (l - 1));
    add(1, r + 1, -x * r);
}

ll get(int ind, int i) {
    ll res = 0;
    for (; i > 0; i -= i & -i)
        res += fen[ind][i];
    return res;
}

// Prefix sum of [1, i];  sum(l, r) = GET(r) - GET(l - 1)
ll GET(int i) {
    return get(0, i) * i - get(1, i);
}
/* Indices up to 1e18 (no compression): fen[2] as map<ll,ll> / gp_hash_table, O(log^2).
   Point update only: one tree is enough. */
