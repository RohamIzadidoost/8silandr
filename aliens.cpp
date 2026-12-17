// ALIENS TRICK (WQS binary search / Lagrange relaxation).
// g(k) = best value using EXACTLY k "items" (segments, groups, edges ...).
// Needs g concave when maximizing (convex when minimizing): check by brute
// force on small inputs (g(k) - g(k-1) must be non-increasing).
// Idea: pay a penalty lam per item and drop the k-constraint -> fast DP.
// solve(lam) = max over solutions of (value - lam * cnt), and among ties
// the SMALLEST cnt.  Then cnt(lam) is non-increasing in lam, and for the
// smallest integer lam with cnt(lam) <= k:  g(k) = best(lam) + lam * k.
// Total O(n log C) instead of O(n k).

// Example: max sum of EXACTLY k disjoint non-empty subarrays (k <= n).
int n; vector<ll> a;
pair<ll, int> solve(ll lam) {                 // {value - lam*cnt, cnt}
    typedef pair<ll, int> P;
    auto best = [](P x, P y) { return x.first != y.first ? (x.first > y.first ? x : y) : (x.second < y.second ? x : y); };
    P out = {0, 0}, in = {LLONG_MIN / 4, 0};  // out: not inside a segment
    for (ll x : a) {
        P ni = best({in.first + x, in.second}, {out.first + x - lam, out.second + 1});
        P no = best(out, ni);                 // close the segment (or not)
        in = ni; out = no;
    }
    return out;
}
ll aliens(int k) {
    ll lo = -3e14, hi = 3e14;                 // must contain every slope g(k)-g(k-1)
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;          // floor, also for negatives
        if (solve(mid).second <= k) hi = mid; else lo = mid + 1;
    }
    return solve(lo).first + lo * k;
}
/* NOTES:
 - Tie-break is the whole trick: smallest cnt + "cnt <= k" + smallest lam.
   (Or: largest cnt, condition cnt >= k, largest lam; never mix them.)
 - MINIMIZING a convex g: solve = min(value + lam * cnt), ties -> smallest cnt,
   smallest lam with cnt <= k, answer = best - lam * k.
 - "AT MOST k": also allow lam >= 0 only (start lo = 0); if solve(0).cnt <= k
   the answer is just solve(0).first.
 - Integer values -> integer slopes -> integer lam is enough; bound lo/hi by
   the largest possible |g(k) - g(k-1)| (here |sum of a|).
 - Typical uses: k segments / k groups partition costs, k edges / k
   centers, IOI "Aliens" (min area of k squares), at most k transactions. */
