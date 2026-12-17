// Implicit treap: array with split/merge by POSITION. O(log n) expected.
mt19937 rng_t(chrono::steady_clock::now().time_since_epoch().count());
struct Nd {
    int pr, sz = 1; ll val, sum; bool rev = 0; Nd *l = 0, *r = 0;
    Nd(ll v) : pr(rng_t()), val(v), sum(v) {}
};
int gsz(Nd* t) { return t ? t->sz : 0; }
ll gsum(Nd* t) { return t ? t->sum : 0; }
void push(Nd* t) {
    if (!t || !t->rev) return;
    swap(t->l, t->r);
    if (t->l) t->l->rev ^= 1;
    if (t->r) t->r->rev ^= 1;
    t->rev = 0;
}
void pull(Nd* t) { t->sz = 1 + gsz(t->l) + gsz(t->r); t->sum = t->val + gsum(t->l) + gsum(t->r); }
void split(Nd* t, int k, Nd*& a, Nd*& b) {     // a = first k elements
    if (!t) { a = b = 0; return; }
    push(t);
    if (gsz(t->l) < k) split(t->r, k - gsz(t->l) - 1, t->r, b), a = t;
    else split(t->l, k, a, t->l), b = t;
    pull(t);
}
Nd* merge(Nd* a, Nd* b) {
    if (!a || !b) return a ? a : b;
    if (a->pr > b->pr) { push(a); a->r = merge(a->r, b); pull(a); return a; }
    push(b); b->l = merge(a, b->l); pull(b); return b;
}
/* USAGE (0-indexed): append: root = merge(root, new Nd(x));
   [l, r] -> split(root, l, A, B); split(B, r - l + 1, B, C);
     reverse: B->rev ^= 1;  sum: gsum(B);  then root = merge(merge(A, B), C);
   insert x at pos: split(root, pos, A, B); root = merge(merge(A, new Nd(x)), B);
   Range add: lazy `add` tag pushed like rev (sum += add * sz).
   Keyed treap (ordered set): split by key (t->val < k) instead of size. */
