// LCA with binary lifting. O(n log n) build, O(log n) query. 0-indexed.
const int LG = 20;
int up[LG][maxn], dep[maxn];
vector<int> g[maxn];
void dfs_lca(int v, int p) {             // call dfs_lca(root, root)
    up[0][v] = p;
    for (int k = 1; k < LG; k++) up[k][v] = up[k - 1][up[k - 1][v]];
    for (int u : g[v]) if (u != p) dep[u] = dep[v] + 1, dfs_lca(u, v);
}
int kth_anc(int v, int k) {              // k-th ancestor (k <= dep[v])
    for (int i = 0; i < LG; i++) if (k >> i & 1) v = up[i][v];
    return v;
}
int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    a = kth_anc(a, dep[a] - dep[b]);
    if (a == b) return a;
    for (int k = LG - 1; k >= 0; k--)
        if (up[k][a] != up[k][b]) a = up[k][a], b = up[k][b];
    return up[0][a];
}
int dist(int a, int b) { return dep[a] + dep[b] - 2 * dep[lca(a, b)]; }
// Deep trees (n ~ 1e6): recursion may overflow, do an iterative BFS order.
