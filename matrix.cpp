//matrix (any size), entries in [0, mod). pow: O(n^3 log b)
struct Matrix {
    int n, m;
    vector<vector<ll>> a;

    Matrix(int n = 0, int m = 0) : n(n), m(m), a(n, vector<ll>(m, 0)) {}

    static Matrix identity(int n) {
        Matrix I(n, n);
        for (int i = 0; i < n; i++) I.a[i][i] = 1 % mod;
        return I;
    }

    // Assumes mod <= 2e9 and all entries are in [0, mod - 1]
    Matrix operator*(const Matrix &b) const {
        assert(m == b.n);
        Matrix c(n, b.m);
        const ll mod2 = (ll)mod * mod;
        for (int i = 0; i < n; i++) {
            for (int k = 0; k < m; k++) {
                if (!a[i][k]) continue;
                for (int j = 0; j < b.m; j++) {
                    c.a[i][j] += a[i][k] * b.a[k][j];
                    if (c.a[i][j] >= mod2) c.a[i][j] -= mod2;
                }
            }
        }
        for (int i = 0; i < n; i++)
            for (int j = 0; j < b.m; j++)
                c.a[i][j] %= mod;
        return c;
    }

    Matrix pow(ll b) const {
        assert(n == m && b >= 0);
        Matrix res = identity(n), base = *this;
        while (b > 0) {
            if (b & 1) res = res * base;
            b >>= 1;
            if (b) base = base * base;
        }
        return res;
    }

    void prnt() const {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++)
                cout << a[i][j] << " \n"[j + 1 == m];
        }
    }
};
/* USAGE (Fibonacci): Matrix M(2, 2); M.a[0][0] = M.a[0][1] = M.a[1][0] = 1;
   M.pow(k).a[0][1] = F(k).  Linear recurrence of order d: d x d companion
   matrix, O(d^3 log k) (for big d use Berlekamp-Massey + lin_rec).
   # walks of length k from u to v = (adj^k)[u][v].
   Exponents mod p-1 (a^F(n) mod p, Fermat): use a Matrix with mod = p - 1. */
