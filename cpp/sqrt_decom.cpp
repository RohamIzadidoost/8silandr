// range add + range sum + point get/assign, 0-indexed, O(sqrt n) per op. Needs n, SQ, N.
long long a[N], b[N/SQ + 2], lz[N/SQ + 2];
// element i -> block i/SQ ; block k = [k*SQ, (k+1)*SQ-1]

void build() {
    for (int i = 0; i < n; ++i) b[i/SQ] += a[i];
}

void update(int l, int r, long long x) {          // a[l..r] += x
    int c_l = l/SQ, c_r = r/SQ;
    if (c_l == c_r) { for (int i=l;i<=r;++i) a[i]+=x, b[c_l]+=x; return; }
    for (int i=l; i<(c_l+1)*SQ; ++i) a[i]+=x, b[c_l]+=x;
    for (int k=c_l+1; k<c_r; ++k)    lz[k]+=x, b[k]+=x*SQ;
    for (int i=c_r*SQ; i<=r; ++i)    a[i]+=x, b[c_r]+=x;
}

long long query(int l, int r) {                   // sum a[l..r]
    long long s = 0;
    int c_l = l/SQ, c_r = r/SQ;
    if (c_l == c_r) { for (int i=l;i<=r;++i) s += a[i]+lz[c_l]; return s; }
    for (int i=l; i<(c_l+1)*SQ; ++i) s += a[i]+lz[c_l];
    for (int k=c_l+1; k<c_r; ++k)    s += b[k];
    for (int i=c_r*SQ; i<=r; ++i)    s += a[i]+lz[c_r];
    return s;
}

long long get(int i) { return a[i] + lz[i/SQ]; }  // single element

void assign(int i, long long v) {                 // a[i] = v
    long long cur = get(i);
    b[i/SQ] += v - cur;
    a[i] = v - lz[i/SQ];   // stored value + lazy = v
}
