struct Query { int l, r, id; };   // S = block size ~ sqrt(n)
bool cmp(Query A, Query B)
{
  if (A.l / S != B.l / S) return A.l / S < B.l / S;
  return A.r > B.r;
}
/* USAGE in main (0-indexed, inclusive queries):
	S = max(1, (int)sqrt(n)); sort(qs.begin(), qs.end(), cmp);
	int L = 0, R = -1;               // current window is empty
	for (auto& q : qs) {
		while (R < q.r) add(++R);
		while (L > q.l) add(--L);
		while (R > q.r) rem(R--);
		while (L < q.l) rem(L++);
		ans[q.id] = cur;
	}
   O((n + q) sqrt n) add/rem calls. Expand before shrinking.
   Many queries: S = n / sqrt(q) is better. */
