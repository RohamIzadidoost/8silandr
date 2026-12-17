bool cmp(pair<pii, int> a, pair<pii, int> b) {
  if (a.F.F / SQ != b.F.F / SQ) return a.F.F < b.F.F;
  return ((a.F.F / SQ) & 1) ? (a.F.S > b.F.S) : (a.F.S < b.F.S);
}

add(1);
int cl = 1, cr = 1;
for (auto que: Q) {
    int l = que.F.F, r = que.F.S, idx = que.S;
    if (cl >= l && cr <= r) {
        while (cr < r) add(++cr);
        while (cl > l) add(--cl);
    }
    if (cl <= l && cr <= r) {
        while (cl < l) rm(cl++);
        while (cr < r) add(++cr);
    }
    if (cl >= l && cr >= r) {
        while (cl > l) add(--cl);
        while (cr > r) rm(cr--);
    }
    if (cl <= l && cr >= r) {
        while (cl < l) rm(cl++);
        while (cr > r) rm(cr--);
    }
    res[idx] = ans;
}
