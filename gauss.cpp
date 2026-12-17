// Gauss-Jordan, doubles. a = n rows x (m+1) cols (last col = b).
// Returns 0: no solution, 1: unique, 2: infinitely many (ans = one of them).
int gauss(vector<vector<double>> a, vector<double>& ans) {
    const double EPS = 1e-9;
    int n = a.size(), m = a[0].size() - 1;
    vector<int> where(m, -1);
    for (int col = 0, row = 0; col < m && row < n; col++) {
        int sel = row;
        for (int i = row; i < n; i++) if (fabs(a[i][col]) > fabs(a[sel][col])) sel = i;
        if (fabs(a[sel][col]) < EPS) continue;
        swap(a[sel], a[row]); where[col] = row;
        for (int i = 0; i < n; i++) if (i != row) {
            double c = a[i][col] / a[row][col];
            for (int j = col; j <= m; j++) a[i][j] -= a[row][j] * c;
        }
        row++;
    }
    ans.assign(m, 0);
    for (int i = 0; i < m; i++) if (where[i] != -1) ans[i] = a[where[i]][m] / a[where[i]][i];
    for (int i = 0; i < n; i++) {
        double s = 0;
        for (int j = 0; j < m; j++) s += ans[j] * a[i][j];
        if (fabs(s - a[i][m]) > EPS) return 0;
    }
    for (int i = 0; i < m; i++) if (where[i] == -1) return 2;
    return 1;
}
// Determinant mod prime p, O(n^3). Entries in [0, p). Matrix-Tree theorem.
ll det_mod(vector<vector<ll>> a, ll p) {
    auto pw = [&](ll b, ll e) { ll r = 1; for (b %= p; e; e >>= 1, b = b * b % p) if (e & 1) r = r * b % p; return r; };
    int n = a.size(); ll det = 1;
    for (int i = 0; i < n; i++) {
        int s = i;
        while (s < n && !a[s][i]) s++;
        if (s == n) return 0;
        if (s != i) swap(a[s], a[i]), det = (p - det) % p;
        det = det * a[i][i] % p;
        ll inv = pw(a[i][i], p - 2);
        for (int r = i + 1; r < n; r++) {
            ll c = a[r][i] * inv % p;
            if (c) for (int j = i; j < n; j++) a[r][j] = ((a[r][j] - c * a[i][j]) % p + p) % p;
        }
    }
    return det;
}
/* NOTES: mod p version of gauss: same steps, divide = multiply by inverse.
   XOR systems (mod 2): rows as bitset<M>, a[i] ^= a[row]: O(n^2 m / 64).
   Rank = number of pivot rows. Inverse matrix: run on [A | I].
   Real determinant: product of pivots, sign flips on each row swap. */
