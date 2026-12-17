=== SQRT TREE ===

[EXPLANATION]
A data structure that performs range queries on an associative operation in O(1) time with O(N log log N) preprocessing. Unlike Sparse Table, it works for any associative operation (like Addition or Matrix Multiplication), not just idempotent ones. 
It recursively divides the array into sqrt(N) blocks. For a query [L, R]:
1. If L and R are in different blocks: result = Suff[L] op Between(blockL+1, blockR-1) op Pref[R].
2. If L and R are in the same block: recurse into that block.

[USE CASES]
- O(1) Range Sum/Product/GCD queries where updates are rare or non-existent.
- When Sparse Table memory is too high (Sparse Table is O(N log N)).
- Operations that are associative but NOT idempotent (where Sparse Table fails).

[SOLVING STRATEGY]
1. Use a power-of-two size N = 2^k for easier block management.
2. Precompute the "Layer" where two indices i and j first belong to different blocks using bit manipulation: `31 - __builtin_clz(clz_layer[i] ^ clz_layer[j])`.
3. 'pref' and 'suff' arrays store prefix/suffix ops within blocks at each level.
4. 'btwn' stores the result of range ops between full blocks.

[CODE] Disjoint Sparse Table: same O(1) query for ANY associative op,
O(n log n) memory/build. (The old sqrt-tree code here crashed: removed.)
const int K = 18, N = 1 << K;        // N >= n
int a[N], dst[K][N], n;
int op(int x, int y) { return x + y; } // any associative op
void build() {                        // a[0..n-1] filled, rest of a[] = 0
    for (int h = 0; (1 << h) < n; h++) {
        int half = 1 << h;
        for (int mid = half; mid < n + half; mid += 2 * half) {
            dst[h][mid - 1] = a[mid - 1];
            for (int i = mid - 2; i >= mid - half; i--) dst[h][i] = op(a[i], dst[h][i + 1]);
            if (mid >= n) continue;
            dst[h][mid] = a[mid];
            for (int j = mid + 1; j < min(mid + half, n); j++) dst[h][j] = op(dst[h][j - 1], a[j]);
        }
    }
}
int qry(int l, int r) {               // op(a[l..r]), inclusive
    if (l == r) return a[l];
    int h = 31 - __builtin_clz(l ^ r);
    return op(dst[h][l], dst[h][r]);
}
