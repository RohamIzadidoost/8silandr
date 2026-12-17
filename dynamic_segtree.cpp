// dynamic (sparse) lazy segment tree: range add, range sum on [1, n] with
// n up to 1e9; nodes created on demand. Ranges are half-open [l, r).
// Memory ~ 4 * Q * log(n) nodes (check() creates both children).
struct node {
    ll sum = 0, lazy = 0;
    node *left = nullptr, *right = nullptr;
};
node *root = new node;

void check (node *x) {
    if ((x -> left) == nullptr) (x -> left) = new node;
    if ((x -> right) == nullptr) (x -> right) = new node;
}

void shift (int l, int r, node * x) {
    (x -> sum) += 1ll * (r - l) * (x -> lazy);
    if (r - l > 1) {
        check(x);
        ((x -> left) -> lazy) += (x -> lazy);
        ((x -> right) -> lazy) += (x -> lazy);
    }
    (x -> lazy) = 0;
}

void upd (int l, int r, int val, int cl = 1, int cr = n + 1, node *x = root) {
    shift(cl, cr, x);
    if (cl >= r || cr <= l) return;
    if (cl >= l && cr <= r) {
        (x -> lazy) += val;
        shift(cl, cr, x);
        return;
    }
    int md = (cl + cr) >> 1;
    check(x);
    upd(l, r, val, cl, md, x -> left);
    upd(l, r, val, md, cr, x -> right);
    (x -> sum) = ((x -> right) -> sum) + ((x -> left) -> sum);
}

ll get (int l, int r, int cl = 1, int cr = n + 1, node *x = root) {
    shift(cl, cr, x);
    if (cl >= r || cr <= l) return 0;
    if (cl >= l && cr <= r) return (x -> sum);
    int md = (cl + cr) >> 1;
    check(x);
    return get(l, r, cl, md, x -> left) + get(l, r, md, cr, x -> right);
}
// USAGE: upd(l, r + 1, v) adds v on [l, r]; get(l, r + 1) = sum of [l, r].
// n near 2^31: use ll for cl/cr (cr = n + 1 overflows int). Offline queries:
// coordinate-compress instead (faster, less memory).
