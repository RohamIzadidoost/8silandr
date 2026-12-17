// Lazy segment tree: range add, range sum + range min. 0-indexed, O(log n).
struct LazySeg {
    int n; vector<ll> sm, mn, lz;
    LazySeg(int n) : n(n), sm(4 * n), mn(4 * n), lz(4 * n) {}
    void app(int x, int l, int r, ll v) { sm[x] += v * (r - l + 1); mn[x] += v; lz[x] += v; }
    void push(int x, int l, int r) {
        if (!lz[x]) return;
        int m = (l + r) / 2;
        app(2 * x, l, m, lz[x]); app(2 * x + 1, m + 1, r, lz[x]); lz[x] = 0;
    }
    void pull(int x) { sm[x] = sm[2 * x] + sm[2 * x + 1]; mn[x] = min(mn[2 * x], mn[2 * x + 1]); }
    void build(const vector<ll>& a, int x, int l, int r) {
        if (l == r) { sm[x] = mn[x] = a[l]; return; }
        int m = (l + r) / 2;
        build(a, 2 * x, l, m); build(a, 2 * x + 1, m + 1, r); pull(x);
    }
    void upd(int ql, int qr, ll v, int x, int l, int r) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { app(x, l, r, v); return; }
        push(x, l, r);
        int m = (l + r) / 2;
        upd(ql, qr, v, 2 * x, l, m); upd(ql, qr, v, 2 * x + 1, m + 1, r); pull(x);
    }
    pair<ll, ll> qry(int ql, int qr, int x, int l, int r) {   // {sum, min}
        if (qr < l || r < ql) return {0, LLONG_MAX};
        if (ql <= l && r <= qr) return {sm[x], mn[x]};
        push(x, l, r);
        int m = (l + r) / 2;
        auto a = qry(ql, qr, 2 * x, l, m), b = qry(ql, qr, 2 * x + 1, m + 1, r);
        return {a.first + b.first, min(a.second, b.second)};
    }
    void build(const vector<ll>& a) { build(a, 1, 0, n - 1); }
    void upd(int l, int r, ll v) { upd(l, r, v, 1, 0, n - 1); }
    pair<ll, ll> qry(int l, int r) { return qry(l, r, 1, 0, n - 1); }
};
/* USAGE: LazySeg st(n); st.build(a); st.upd(l, r, +v); auto [s, m] = st.qry(l, r);
   Range ASSIGN: keep a flag `has[x]` + value; app() sets sm = v*len, mn = v.
   Assign + add together: lazy = (set?, add) pair; applying set clears add.
   Other ops: change app (effect of a lazy tag on a node), push, pull. */
