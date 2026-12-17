void upd (int x, int y, int v) {
    for (; x <= n; x += x & (-x))
        for (int i = y; i <= m; i += i & (-i))
            fen[x][i] += v;
}
 
ll get (int x, int y) {
    int res = 0;
    for (; x; x -= x & (-x))
        for (int i = y; i; i -= i & (-i))
            res += fen[x][i];
    return res;
}

int get (int x1, int y1, int x2, int y2) {
    return get(x2, y2) - get(x2, y1 - 1) - get(x1 - 1, y2) + get(x1 - 1, y1 - 1);
}
