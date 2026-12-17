// Extended GCD: returns g = gcd(a, b) and x, y with a*x + b*y = g.
ll ext_gcd(ll a, ll b, ll& x, ll& y) {
    if (!b) { x = 1, y = 0; return a; }
    ll g = ext_gcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}
// Inverse of a mod m (needs gcd(a, m) = 1), m need not be prime.
ll inv_mod(ll a, ll m) { ll x, y; ext_gcd(a, m, x, y); return (x % m + m) % m; }
// CRT: x = a1 (mod m1), x = a2 (mod m2), moduli need not be coprime.
// Returns {x, lcm} with 0 <= x < lcm, or {-1, -1} if no solution.
pair<ll, ll> crt(ll a1, ll m1, ll a2, ll m2) {
    ll x, y, g = ext_gcd(m1, m2, x, y);
    if ((a2 - a1) % g) return {-1, -1};
    ll l = m1 / g * m2;
    ll t = (__int128)((a2 - a1) / g % (m2 / g)) * x % (m2 / g);
    ll r = ((__int128)m1 * t + a1) % l;
    return {(r + l) % l, l};
}
// Many equations: fold crt() left to right, start with {0, 1}.
// Linear Diophantine a*x + b*y = c: solvable iff g | c;
// x = x0*c/g + k*b/g, y = y0*c/g - k*a/g.
