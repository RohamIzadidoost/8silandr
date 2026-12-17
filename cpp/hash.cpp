// Double polynomial hash (2 mods, random base). 0-indexed,
// get(l, r) = hash of s[l..r-1] (half-open) as a pair.
const ll M1 = 1e9 + 7, M2 = 998244353;
mt19937 rh(chrono::steady_clock::now()
            .time_since_epoch().count());
const ll B = rh() % 900000000 + 300;      // random base
struct Hash {
  int n; vector<ll> h1, h2, p1, p2;
  Hash(const string& s) : n(s.size()), h1(n + 1),
      h2(n + 1), p1(n + 1, 1), p2(n + 1, 1) {
    for (int i = 0; i < n; i++) {
      h1[i + 1] = (h1[i] * B + s[i]) % M1;
      h2[i + 1] = (h2[i] * B + s[i]) % M2;
      p1[i + 1] = p1[i] * B % M1;
      p2[i + 1] = p2[i] * B % M2;
    }
  }
  pair<ll, ll> get(int l, int r) {
    ll x = (h1[r] - h1[l] * p1[r - l]) % M1;
    ll y = (h2[r] - h2[l] * p2[r - l]) % M2;
    return {(x + M1) % M1, (y + M2) % M2};
  }
};
// Palindrome check in O(1): hash s and reversed s.
// s[l..r-1] palindrome <=> F.get(l, r) == R.get(n-r, n-l)
struct PalHash {
  int n; Hash F, R;
  PalHash(const string& s) : n(s.size()), F(s),
      R(string(s.rbegin(), s.rend())) {}
  bool pal(int l, int r) {        // [l, r), empty -> true
    return F.get(l, r) == R.get(n - r, n - l);
  }
};
/* USAGE: Hash H(s); H.get(l1, r1) == H.get(l2, r2)
   -> equal substrings (w.h.p.). Compare substrings of two
   strings: build Hash on each (same B). PalHash P(s);
   P.pal(l, r). Longest palindrome centered at i: binary
   search on the radius with pal (O(n log n)), or Manacher.
   LCP / lexicographic compare: binary search the LCP
   with get, then compare the next char. Fast single
   mod: 2^61-1 with
   __int128 multiplication. */
