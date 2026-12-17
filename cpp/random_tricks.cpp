// Randomized tricks. One generator for everything:
mt19937_64 rg(chrono::steady_clock::now()
              .time_since_epoch().count());
typedef unsigned long long u64;

// ---- 1. SUM hashing of multisets (u64 wraps) ----
// rv[x] random; hash(multiset) = sum rv[x]. Unlike XOR it
// keeps multiplicities. pre[i] = rv[a1] + ... + rv[ai].
// a[l..r] is a permutation of 1..k (k = r-l+1)
//   <=> pre[r] - pre[l-1] == pv[k], pv[k] = rv[1]+..+rv[k]
// a[l1..r1] and b[l2..r2] same multiset <=> equal sums.

// ---- 2. every value occurs a MULTIPLE of k times ----
// Count subarrays where each value's count % k == 0.
// H = sum rv[x] * (cnt[x] % k); good <=> H[r] == H[l-1].
ll count_mult_k(const vector<int>& a, int k) { // a: 0..V
  int V = *max_element(a.begin(), a.end()) + 1;
  vector<u64> rv(V); for (auto& x : rv) x = rg();
  vector<int> c(V, 0);
  map<u64, int> seen; seen[0] = 1;
  u64 H = 0; ll res = 0;
  for (int x : a) {
    if (++c[x] == k) c[x] = 0, H -= rv[x] * (k - 1);
    else H += rv[x];
    res += seen[H]++;
  }
  return res;
}
// Exactly k times (e.g. k = 3): same hash + two pointers
// so that no value appears > k times inside the window.

// ---- 3. random sampling (answer hits >= half) ----
// Ghd: max g dividing >= ceil(n/2) elements.
// n = 1e6, a <= 1e12: ~1.5 s.
// A random a_i is a multiple of the answer w.p. >= 1/2:
// try ~12 random x, answer must divide x.
ll ghd(const vector<ll>& a) {
  int n = a.size(); ll best = 1;
  for (int it = 0; it < 12; it++) {
    ll x = a[rg() % n];
    vector<ll> dv;                       // divisors of x
    for (ll d = 1; d * d <= x; d++) if (x % d == 0) {
      dv.pb(d); if (d * d != x) dv.pb(x / d);
    }
    sort(dv.begin(), dv.end());
    vector<int> cnt(dv.size(), 0);       // cnt[gcd(a_i,x)]
    for (ll y : a) cnt[lower_bound(dv.begin(), dv.end(),
                  __gcd(x, y)) - dv.begin()]++;
    for (int i = dv.size() - 1; i >= 0; i--) {
      if (dv[i] <= best) break;
      int s = 0;          // # elements divisible by dv[i]
      for (int j = i; j < (int)dv.size(); j++)
        if (dv[j] % dv[i] == 0) s += cnt[j];
      if (2 * s >= n) { best = dv[i]; break; }
    }
  }
  return best;
}
// Majority (> n/2) element: pick random a_i, count it,
// 30 tries. Also: an element with freq > n/k on a range
// -> sample ~25 random positions of the range, check each
// candidate's freq with sorted position lists.

// ---- 4. Freivalds: check A * B == C in O(n^2 * T) ----
bool freivalds(const vector<vector<ll>>& A,
    const vector<vector<ll>>& B,
    const vector<vector<ll>>& C, ll p, int T = 20) {
  int n = A.size();
  auto mul = [&](const vector<vector<ll>>& M,
                 const vector<ll>& v) {
    vector<ll> r(n, 0);
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
      r[i] = (r[i] + M[i][j] * v[j]) % p;
    return r;
  };
  while (T--) {
    vector<ll> v(n); for (auto& x : v) x = rg() % p;
    if (mul(A, mul(B, v)) != mul(C, v)) return false;
  }
  return true;   // wrong answer prob <= (1/p)^T
}

// ---- 5. neighbourhood hashing ----
// h[v] = sum of rv[u] over neighbours u.
// h[u] == h[v]                 <=> N(u) == N(v)  (open)
// h[u] + rv[u] == h[v] + rv[v] <=> N[u] == N[v]  (closed)
// Same idea: set equality of edge lists, "same friends".
ll count_twins(const vector<vector<int>>& g, bool closed) {
  int n = g.size(); vector<u64> rv(n), h(n, 0);
  for (auto& x : rv) x = rg();
  for (int v = 0; v < n; v++) {
    for (int u : g[v]) h[v] += rv[u];
    if (closed) h[v] += rv[v];
  }
  map<u64, int> c; ll res = 0;
  for (int v = 0; v < n; v++) res += c[h[v]]++;
  return res;                 // # pairs u < v with equal N
}

// ---- 6. tree isomorphism hashing ----
// hash(v) = prod over children c of (R[ht(v)] + hash(c))
// mod 2^61-1, leaf = 1, R[h] random per height.
// Unrooted: compute from the center (2 centers -> take the
// pair {min, max} of the two hashes).
const u64 MD = (1ULL << 61) - 1;
u64 mulm(u64 a, u64 b) {
  __uint128_t c = (__uint128_t)a * b;
  u64 r = (u64)(c & MD) + (u64)(c >> 61);
  return r >= MD ? r - MD : r;
}
vector<u64> RH;                   // random value per height
pair<u64, int> thash(int v, int p,
    const vector<vector<int>>& g) {   // {hash, height}
  vector<u64> ch; int h = 0;
  for (int u : g[v]) if (u != p) {
    auto [x, hu] = thash(u, v, g);
    ch.pb(x); h = max(h, hu + 1);
  }
  while ((int)RH.size() <= h) RH.pb(rg() % MD);
  u64 r = 1;
  for (u64 x : ch) r = mulm(r, (RH[h] + x) % MD);
  return {r, h};
}
vector<int> centers(const vector<vector<int>>& g) {
  int n = g.size(); vector<int> deg(n), lf, c;
  for (int i = 0; i < n; i++)
    if ((deg[i] = g[i].size()) <= 1) lf.pb(i);
  int left = n;
  while (left > 2) {
    vector<int> nx; left -= lf.size();
    for (int v : lf) for (int u : g[v])
      if (--deg[u] == 1) nx.pb(u);
    lf = nx;
  }
  return lf;                      // 1 or 2 centers
}
pair<u64, u64> tree_hash(const vector<vector<int>>& g) {
  vector<u64> hs;
  for (int c : centers(g)) hs.pb(thash(c, -1, g).F);
  sort(hs.begin(), hs.end());
  return {hs[0], hs.back()};
}

// ---- 7. color coding: simple path with k vertices ----
// Color vertices randomly with k colors; dp[mask][v] =
// colorful path using colors of mask, ending at v.
// One try works w.p. k!/k^k >= e^-k: ~3 e^k tries.
// O(tries * 2^k * (n + m)). Works for k <= ~10.
bool path_k(const vector<vector<int>>& g, int k,
            int tries) {
  int n = g.size();
  if (k == 1) return n > 0;
  for (int t = 0; t < tries; t++) {
    vector<int> col(n);
    for (auto& x : col) x = rg() % k;
    vector<vector<char>> dp(1 << k, vector<char>(n, 0));
    for (int v = 0; v < n; v++) dp[1 << col[v]][v] = 1;
    for (int m = 1; m < (1 << k); m++)
      for (int v = 0; v < n; v++) if (dp[m][v])
        for (int u : g[v]) if (!(m >> col[u] & 1))
          dp[m | 1 << col[u]][u] = 1;
    for (int v = 0; v < n; v++)
      if (dp[(1 << k) - 1][v]) return true;
  }
  return false;
}
// Same for k-cycles, k-subtrees, weighted (dp max).

// ---- 8. Schwartz-Zippel: general max matching ----
// Tutte matrix: T[u][v] = x, T[v][u] = -x (x random mod p)
// for every edge. max matching = rank(T) / 2 w.h.p.
// O(n^3). (Polynomial identity test: evaluate both sides
// at a random point mod a big prime.)
int matching_size(int n, const vector<pii>& edges) {
  const ll p = 1e9 + 7;
  auto pw = [&](ll b, ll e) { ll r = 1; b %= p;
    for (; e; e >>= 1, b = b * b % p) if (e & 1)
      r = r * b % p; return r; };
  vector<vector<ll>> T(n, vector<ll>(n, 0));
  for (auto [u, v] : edges) if (u != v) {
    ll x = rg() % (p - 1) + 1;
    T[u][v] = x; T[v][u] = p - x;
  }
  int rank = 0;                    // Gauss mod p
  for (int c = 0; c < n && rank < n; c++) {
    int piv = -1;
    for (int r = rank; r < n; r++) if (T[r][c]) piv = r;
    if (piv < 0) continue;
    swap(T[piv], T[rank]);
    ll iv = pw(T[rank][c], p - 2);
    for (int r = 0; r < n; r++)
      if (r != rank && T[r][c]) {
        ll f = T[r][c] * iv % p;
        for (int j = c; j < n; j++)
          T[r][j] = (T[r][j] - f * T[rank][j] % p + p) % p;
      }
    rank++;
  }
  return rank / 2;
}
/* MORE: shuffle the input before incremental algorithms
   (MEC, treap build, quick select) to kill worst cases.
   XOR-hash a permutation / set: see random.cpp (only
   exact when the window length is fixed, duplicates
   cancel). Random base for string hashing: hash.cpp. */
