// queries Q[i] = {{l, r}, idx}, SQ = block size ~ sqrt(n) (or n / sqrt(q))
bool cmp(pair<pii, int> a, pair<pii, int> b) {
  if (a.F.F / SQ != b.F.F / SQ) return a.F.F < b.F.F;
  return ((a.F.F / SQ) & 1) ? (a.F.S > b.F.S) : (a.F.S < b.F.S);  // odd-even trick
}
// sort(Q.begin(), Q.end(), cmp);  1-indexed, inclusive [l, r]
int cl = 1, cr = 0;                 // current window is empty
for (auto que: Q) {
    int l = que.F.F, r = que.F.S, idx = que.S;
    while (cl > l) add(--cl);       // expand first ...
    while (cr < r) add(++cr);
    while (cl < l) rm(cl++);        // ... then shrink: rm() only sees
    while (cr > r) rm(cr--);        //     elements inside the window
    res[idx] = ans;
}
/* O((n + q) sqrt n) add/rm calls. Shrinking before expanding can call rm()
   on an element that is not in the window (breaks set/multiset/max logic).
   Mo with updates: block n^(2/3), sort by (l/B, r/B, t), also move time t. */
