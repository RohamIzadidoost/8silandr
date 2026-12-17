// Deterministic Miller-Rabin for n < 2^64, and Pollard rho.
typedef unsigned long long ull;
ull mulmod(ull a, ull b, ull m) { return (unsigned __int128)a * b % m; }
ull powmod_u(ull a, ull e, ull m) {
    ull r = 1;
    for (a %= m; e; e >>= 1, a = mulmod(a, a, m)) if (e & 1) r = mulmod(r, a, m);
    return r;
}
bool is_prime(ull n) {
    if (n < 2) return false;
    for (ull p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37})
        if (n % p == 0) return n == p;
    ull d = n - 1; int s = __builtin_ctzll(d); d >>= s;
    for (ull a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
        ull x = powmod_u(a, d, n);
        if (x == 0 || x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int i = 1; i < s && comp; i++)
            if ((x = mulmod(x, x, n)) == n - 1) comp = false;
        if (comp) return false;
    }
    return true;
}
mt19937_64 rng_pr(chrono::steady_clock::now().time_since_epoch().count());
ull pollard(ull n) {                     // a non-trivial factor of composite n
    if (n % 2 == 0) return 2;
    while (true) {
        ull x = rng_pr() % n, y = x, c = rng_pr() % (n - 1) + 1, d = 1;
        auto f = [&](ull v) { return (mulmod(v, v, n) + c) % n; };
        while (d == 1) x = f(x), y = f(f(y)), d = __gcd(x > y ? x - y : y - x, n);
        if (d != n) return d;
    }
}
void factor(ull n, vector<ull>& out) {   // prime factors (unsorted, repeated)
    if (n == 1) return;
    if (is_prime(n)) { out.push_back(n); return; }
    ull d = pollard(n);
    factor(d, out); factor(n / d, out);
}
