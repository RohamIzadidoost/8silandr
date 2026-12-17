// ===================== FFT / NTT TEMPLATE =====================
// conv(a, b)    : exact integer convolution via complex FFT.
//                 Safe while every result value is below ~1e14.
// convMod(a, b) : convolution modulo 998244353 via NTT (always exact).
// Both return c with c[i] = sum_{q} a[q] * b[i-q], size |a|+|b|-1.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef complex<double> cd;

void fft(vector<cd>& a) {
    int n = a.size(), L = __builtin_ctz(n);
    static vector<complex<long double>> R(2, 1);
    static vector<cd> rt(2, 1);
    for (static int k = 2; k < n; k *= 2) {          // roots, built once
        R.resize(n); rt.resize(n);
        auto x = polar(1.0L, acosl(-1) / k);
        for (int i = k; i < 2 * k; i++) rt[i] = R[i] = (i & 1) ? R[i / 2] * x : R[i / 2];
    }
    vector<int> rev(n);
    for (int i = 0; i < n; i++) rev[i] = (rev[i / 2] | (i & 1) << L) / 2;
    for (int i = 0; i < n; i++) if (i < rev[i]) swap(a[i], a[rev[i]]);
    for (int k = 1; k < n; k *= 2)
        for (int i = 0; i < n; i += 2 * k)
            for (int j = 0; j < k; j++) {
                cd z = rt[j + k] * a[i + j + k];
                a[i + j + k] = a[i + j] - z;
                a[i + j] += z;
            }
}

vector<ll> conv(const vector<ll>& a, const vector<ll>& b) {
    if (a.empty() || b.empty()) return {};
    int need = a.size() + b.size() - 1, n = 1;
    while (n < need) n <<= 1;
    if (n < 2) n = 2;
    vector<cd> in(n), out(n);
    for (size_t i = 0; i < a.size(); i++) in[i].real(a[i]);
    for (size_t i = 0; i < b.size(); i++) in[i].imag(b[i]);
    fft(in);
    for (cd& x : in) x *= x;
    for (int i = 0; i < n; i++) out[i] = in[-i & (n - 1)] - conj(in[i]);
    fft(out);
    vector<ll> res(need);
    for (int i = 0; i < need; i++) res[i] = llround(imag(out[i]) / (4.0 * n));
    return res;
}

const ll MOD = 998244353;
ll pw(ll b, ll e) { ll r = 1; b %= MOD; for (; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }

void ntt(vector<ll>& a, bool inv) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        ll w = pw(3, (MOD - 1) / len);
        if (inv) w = pw(w, MOD - 2);
        for (int i = 0; i < n; i += len) {
            ll wn = 1;
            for (int j = 0; j < len / 2; j++, wn = wn * w % MOD) {
                ll u = a[i + j], v = a[i + j + len / 2] * wn % MOD;
                a[i + j] = u + v < MOD ? u + v : u + v - MOD;
                a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + MOD;
            }
        }
    }
    if (inv) { ll ni = pw(n, MOD - 2); for (ll& x : a) x = x * ni % MOD; }
}

vector<ll> convMod(vector<ll> a, vector<ll> b) {
    if (a.empty() || b.empty()) return {};
    int need = a.size() + b.size() - 1, n = 1;
    while (n < need) n <<= 1;
    a.resize(n); b.resize(n);
    for (ll& x : a) x = ((x % MOD) + MOD) % MOD;
    for (ll& x : b) x = ((x % MOD) + MOD) % MOD;
    ntt(a, false); ntt(b, false);
    for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % MOD;
    ntt(a, true);
    a.resize(need);
    return a;
}
// =================== END TEMPLATE ===================

#ifdef TEST
int main() {
    mt19937 rng(1);
    for (int it = 0; it < 300; it++) {
        int n = rng() % 60 + 1, m = rng() % 60 + 1;
        vector<ll> a(n), b(m);
        for (auto& x : a) x = (ll)(rng() % 2000001) - 1000000;
        for (auto& x : b) x = (ll)(rng() % 2000001) - 1000000;
        vector<ll> br(n + m - 1, 0);
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) br[i + j] += a[i] * b[j];
        auto c1 = conv(a, b), c2 = convMod(a, b);
        for (int i = 0; i < n + m - 1; i++) {
            assert(c1[i] == br[i]);
            assert(c2[i] == ((br[i] % MOD) + MOD) % MOD);
        }
    }
    // big test: 5e5 x 5e5, values up to 1000
    vector<ll> a(500000, 1000), b(500000, 1000);
    auto t0 = clock(); auto c = conv(a, b); auto t1 = clock(); auto d = convMod(a, b); auto t2 = clock();
    assert(c[499999] == 500000LL * 1000000);
    printf("ok  fft %.2fs  ntt %.2fs\n", double(t1 - t0) / CLOCKS_PER_SEC, double(t2 - t1) / CLOCKS_PER_SEC);
}
#endif