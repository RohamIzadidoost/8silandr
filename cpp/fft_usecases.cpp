// FFT use cases. Needs fft(), conv(), convMod() (fft.cpp).
typedef vector<ll> vl;

// ---- 1. convolution mod ANY M (1e9+7): split FFT ----
// a, b in [0, M). Exact for n ~ 1e6, M ~ 1e9 (KACTL).
vl convAny(const vl& a, const vl& b, ll M) {
  if (a.empty() || b.empty()) return {};
  vl res(a.size() + b.size() - 1);
  int n = 2, cut = sqrt(M);
  while (n < (int)res.size()) n <<= 1;
  vector<cd> L(n), R(n), ol(n), os(n);
  for (int i = 0; i < (int)a.size(); i++)
    L[i] = cd(a[i] / cut, a[i] % cut);
  for (int i = 0; i < (int)b.size(); i++)
    R[i] = cd(b[i] / cut, b[i] % cut);
  fft(L), fft(R);
  for (int i = 0; i < n; i++) {
    int j = -i & (n - 1);
    ol[j] = (L[i] + conj(L[j])) * R[i] / (2.0 * n);
    os[j] = (L[i] - conj(L[j])) * R[i] / (2.0 * n)
            / cd(0, 1);
  }
  fft(ol), fft(os);
  for (int i = 0; i < (int)res.size(); i++) {
    ll av = llround(real(ol[i])) % M;
    ll bv = (llround(imag(ol[i])) + llround(real(os[i])))
            % M;
    ll cv = llround(imag(os[i])) % M;
    res[i] = ((av * cut + bv) % M * cut + cv) % M;
  }
  return res;
}

// ---- 2. big integer multiplication (decimal strings) ----
string mulBig(const string& x, const string& y) {
  vl a, b;
  for (int i = x.size() - 1; i >= 0; i--) a.pb(x[i] - '0');
  for (int i = y.size() - 1; i >= 0; i--) b.pb(y[i] - '0');
  vl c = conv(a, b); ll car = 0;  // c[i] <= 9*9*len: fine
  for (auto& d : c) d += car, car = d / 10, d %= 10;
  while (car) c.pb(car % 10), car /= 10;
  while (c.size() > 1 && c.back() == 0) c.pop_back();
  string s; for (int i = c.size() - 1; i >= 0; i--)
    s += char('0' + c[i]);
  return s;
}

// ---- 3. counting sums / differences of pairs ----
// fa[v] = # of v in A (values 0..V). conv(fa, fb)[s] =
// # pairs (a, b) with a + b = s.
// a - b = s: reverse fb -> index s + V (offset V).
// Pairs i < j in ONE array with a_i + a_j = s:
//   (conv(f, f)[s] - (s even ? f[s/2] : 0)) / 2.
// Triples: conv(conv(f, f), f), subtract i = j cases
//   (inclusion-exclusion with f(2x) and f(3x) terms).
vl pairDiff(const vl& fa, const vl& fb) { // idx s+V
  vl rb(fb.rbegin(), fb.rend());
  return conv(fa, rb);            // V = fb.size() - 1
}

// ---- 4. pattern matching with wildcards '?' ----
// pos i matches <=> sum_j P_j T_{i+j} (P_j - T_{i+j})^2 = 0
// with '?' -> 0 (letters -> 1..26). 3 convolutions.
vector<int> wildMatch(const string& t, const string& p) {
  int n = t.size(), m = p.size();
  if (m > n) return {};
  vl T1(n), T2(n), T3(n), P1(m), P2(m), P3(m);
  for (int i = 0; i < n; i++) {
    ll v = t[i] == '?' ? 0 : t[i] - 'a' + 1;
    T1[i] = v; T2[i] = v * v; T3[i] = v * v * v;
  }
  for (int j = 0; j < m; j++) {   // reversed pattern
    ll v = p[m-1-j] == '?' ? 0 : p[m-1-j] - 'a' + 1;
    P1[j] = v; P2[j] = v * v; P3[j] = v * v * v;
  }
  vl A = conv(T1, P3), B = conv(T2, P2), C = conv(T3, P1);
  vector<int> res;            // starting positions
  for (int i = 0; i + m <= n; i++) {
    int k = i + m - 1;
    if (A[k] - 2 * B[k] + C[k] == 0) res.pb(i);
  }
  return res;
}
// Values up to 26^4 * m < 1e14: conv() is exact.
// No wildcard in T: only P has '?', still works.

// ---- 5. # matching characters at every shift ----
// Each letter c: A = [t_i == c], B = reversed [p_j == c]
// match[i] += conv(A, B)[i + m - 1]. O(sigma n log n).
// Mismatches (Hamming) = m - match. Use for "at most k
// mismatches" and for DNA alphabets (sigma = 4).
vl matchCount(const string& t, const string& p) {
  int n = t.size(), m = p.size();
  if (m > n) return {};
  vl res(n - m + 1, 0);
  for (char c = 'a'; c <= 'z'; c++) {
    vl A(n), B(m); bool any = false;
    for (int j = 0; j < m; j++)
      any |= (B[j] = p[m - 1 - j] == c);
    if (!any) continue;
    for (int i = 0; i < n; i++) A[i] = t[i] == c;
    vl C = conv(A, B);
    for (int i = 0; i + m <= n; i++) res[i] += C[i + m - 1];
  }
  return res;
}

// ---- 6. product of many polynomials (D&C) ----
// Knapsack-count / generating functions: prod (1 + x^w_i),
// prod (sum_{j<=c_i} x^j)... O(N log^2 N) mod 998244353.
vl prodAll(vector<vl>& ps, int l, int r) {   // [l, r)
  if (r - l == 1) return ps[l];
  int m = (l + r) / 2;
  return convMod(prodAll(ps, l, m), prodAll(ps, m, r));
}

// ---- 7. polynomial inverse mod x^k (998244353) ----
// B = A^-1 mod x^k, needs A[0] != 0. Newton:
// B <- B (2 - A B), doubling the precision. O(k log k).
vl polyInv(const vl& A, int k) {
  vl B = {pw(A[0], MOD - 2)};
  for (int len = 1; len < k; len <<= 1) {
    vl a(A.begin(), A.begin() + min((int)A.size(),
                                    2 * len));
    vl t = convMod(a, B); t.resize(2 * len);
    for (auto& x : t) x = (MOD - x) % MOD;
    t[0] = (t[0] + 2) % MOD;
    B = convMod(B, t); B.resize(2 * len);
  }
  B.resize(k); return B;
}
// Division A = Q B + R: reverse A, B; Q^R = A^R * inv(B^R)
//   mod x^(n-m+1); R = A - Q B.
// Series 1/(1 - x - x^2) etc: polyInv gives coefficients.
/* MORE: power of a polynomial: repeated squaring with
   convMod (trim to needed degree). Counting k-sums with
   repetition: f^k. Mod 1e9+7 anywhere above: convAny.
   2D convolution: flatten rows with stride >= 2 * W.
   Circular convolution of length n: conv, then fold
   c[i] + c[i + n]. Cross-correlation (best alignment):
   conv(a, reversed b). Multipoint eval / interpolation /
   log / exp: rarely needed, O(n log^2 n) / O(n log n). */
