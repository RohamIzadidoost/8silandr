// ll fen[maxn][maxm]; 1-indexed, n x m grid
void upd (int x, int y, ll v) {     // a[x][y] += v
    for (; x <= n; x += x & (-x))
        for (int i = y; i <= m; i += i & (-i))
            fen[x][i] += v;
}
 
ll get (int x, int y) {             // sum of a[1..x][1..y]
    ll res = 0;
    for (; x; x -= x & (-x))
        for (int i = y; i; i -= i & (-i))
            res += fen[x][i];
    return res;
}

ll get (int x1, int y1, int x2, int y2) {
    return get(x2, y2) - get(x2, y1 - 1) - get(x1 - 1, y2) + get(x1 - 1, y1 - 1);
}
/* Coordinates up to 1e9 online: replace fen by map<pair<int,int>,ll> (log^2 * log).
   Offline: compress coordinates first. */
