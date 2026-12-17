ll pwm(ll b, ll e, ll m) {               // m < 3e9 (else __int128 products)
    ll r = 1 % m;
    for (b %= m; e; e >>= 1, b = b * b % m) if (e & 1) r = r * b % m;
    return r;
}
// Euler phi of one n, O(sqrt n). Sieve: ph[i] = i; for prime i (ph[i] == i):
// for j = i, 2i, ...: ph[j] -= ph[j] / i.   a^phi(m) = 1 (mod m) if gcd(a,m)=1.
ll phi(ll n) {
    ll r = n;
    for (ll p = 2; p * p <= n; p++) if (n % p == 0) { while (n % p == 0) n /= p; r -= r / p; }
    if (n > 1) r -= r / n;
    return r;
}
// Baby-step giant-step: smallest x >= 0 with a^x = b (mod m), gcd(a, m) = 1.
// -1 if none. O(sqrt m).
ll bsgs(ll a, ll b, ll m) {
    a %= m; b %= m;
    ll k = sqrtl(m) + 1, ak = pwm(a, k, m);
    unordered_map<ll, ll> val;
    for (ll q = 0, cur = b; q <= k; q++) val[cur] = q, cur = cur * a % m;   // b * a^q
    for (ll p = 1, cur = 1; p <= k; p++) {
        cur = cur * ak % m;                                                 // a^(pk)
        if (val.count(cur)) return p * k - val[cur];
    }
    return -1;
}
// Tonelli-Shanks: x with x^2 = a (mod p), p prime. -1 if none; other root p - x.
ll sqrt_mod(ll a, ll p) {
    a %= p;
    if (a == 0 || p == 2) return a;
    if (pwm(a, (p - 1) / 2, p) != 1) return -1;
    ll s = p - 1; int r = 0;
    while (s % 2 == 0) s /= 2, r++;
    ll z = 2;
    while (pwm(z, (p - 1) / 2, p) != p - 1) z++;
    ll x = pwm(a, (s + 1) / 2, p), b = pwm(a, s, p), g = pwm(z, s, p);
    while (b != 1) {
        ll t = b; int i = 0;
        while (t != 1) t = t * t % p, i++;
        ll gs = pwm(g, 1LL << (r - i - 1), p);
        g = gs * gs % p; x = x * gs % p; b = b * g % p; r = i;
    }
    return x;
}
// Lucas: C(n, k) mod small prime p (n, k up to 1e18). O(p) init.
vector<ll> fct;
void lucas_init(ll p) { fct.assign(p, 1); for (ll i = 1; i < p; i++) fct[i] = fct[i - 1] * i % p; }
ll lucas(ll n, ll k, ll p) {
    if (k < 0 || k > n) return 0;
    if (k == 0) return 1;
    ll a = n % p, b = k % p;
    if (b > a) return 0;
    ll c = fct[a] * pwm(fct[b] * fct[a - b] % p, p - 2, p) % p;
    return c * lucas(n / p, k / p, p) % p;
}
// Berlekamp-Massey: shortest c with s[i] = sum_j c[j] * s[i-1-j] (mod prime p).
// Give >= 2 * (order) terms.
vector<ll> berlekamp_massey(vector<ll> s, ll p) {
    int n = s.size(), L = 0, m = 0; ll b = 1;
    vector<ll> C(n), B(n), T;
    C[0] = B[0] = 1;
    for (int i = 0; i < n; i++) {
        m++;
        ll d = s[i] % p;
        for (int j = 1; j <= L; j++) d = (d + C[j] * s[i - j]) % p;
        if (!d) continue;
        T = C; ll coef = d * pwm(b, p - 2, p) % p;
        for (int j = m; j < n; j++) C[j] = ((C[j] - coef * B[j - m]) % p + p) % p;
        if (2 * L > i) continue;
        L = i + 1 - L; B = T; b = d; m = 0;
    }
    C.resize(L + 1); C.erase(C.begin());
    for (ll& x : C) x = (p - x) % p;
    return C;
}
// k-th term (0-indexed) of s[i] = sum tr[j] * s[i-1-j]; S = first terms.
// O(d^2 log k), d = tr.size().
ll lin_rec(vector<ll> S, vector<ll> tr, ll k, ll p) {
    int n = tr.size();
    auto comb = [&](vector<ll> a, vector<ll> b) {
        vector<ll> res(2 * n + 1);
        for (int i = 0; i <= n; i++) for (int j = 0; j <= n; j++) res[i + j] = (res[i + j] + a[i] * b[j]) % p;
        for (int i = 2 * n; i > n; i--) for (int j = 0; j < n; j++)
            res[i - 1 - j] = (res[i - 1 - j] + res[i] * tr[j]) % p;
        res.resize(n + 1); return res;
    };
    vector<ll> pol(n + 1), e(pol);
    pol[0] = e[1] = 1;
    for (++k; k; k /= 2) { if (k % 2) pol = comb(pol, e); e = comb(e, e); }
    ll res = 0;
    for (int i = 0; i < n; i++) res = (res + pol[i + 1] * S[i]) % p;
    return res;
}
/* USAGE: nth term of any linear recurrence mod p: compute first ~2d+10 terms
   by brute force, tr = berlekamp_massey(terms, p), ans = lin_rec(terms, tr, n, p).
   Works for DP counts with fixed transitions (e.g. # tilings, matrix powers). */
