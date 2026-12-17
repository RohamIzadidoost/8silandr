void fwht(vector<int>& a, bool inv) {
    int n = a.size();
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += 2 * len) {
            for (int j = 0; j < len; j++) {
                int u = a[i+j], v = a[i+len+j];
                a[i+j] = u + v;
                a[i+len+j] = u - v;
                if (inv) { a[i+j] /= 2; a[i+len+j] /= 2; }
            }
        }
    }
}
/* USAGE (XOR convolution c[i ^ j] += a[i] * b[j]), size = power of 2:
   fwht(a, 0); fwht(b, 0); for i: a[i] *= b[i]; fwht(a, 1);  // a = c
   Under a mod: replace "/= 2" by "* inv2 % mod" and keep values in [0, mod).
   OR  conv: forward a[i+len+j] += a[i+j];  inverse  -= (no division).
   AND conv: forward a[i+j] += a[i+len+j];  inverse  -= (no division). */
