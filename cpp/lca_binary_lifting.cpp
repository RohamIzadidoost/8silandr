// LCA, K-th Ancestor & Distance (Binary Lifting) | Build: O(N log N), Query: O(log N)
// - 1-indexed. Init: dep[root] = 0; dfs_lca(root, 0);
// - Uses MX = 2e5+5 (avoids 80MB array on global N = 1e6+7; adjust MX if needed).
// - jump(u, k) returns 0 if k > dep[u]. is_anc(u, v): true iff u is ancestor of v.
const int MX = 2e5 + 5, LOG = 20;
vector<int> adj[MX];
int up[MX][LOG], dep[MX], tin[MX], tout[MX], timer;

void dfs_lca(int u, int p) {
    tin[u] = ++timer;
    up[u][0] = p;
    for (int j = 1; j < LOG; j++) up[u][j] = up[up[u][j - 1]][j - 1];
    for (int v : adj[u])
        if (v != p) dep[v] = dep[u] + 1, dfs_lca(v, u);
    tout[u] = timer;
}

bool is_anc(int u, int v) { return tin[u] <= tin[v] && tout[v] <= tout[u]; }

int jump(int u, int k) {
    if (k > dep[u]) return 0;
    for (int j = 0; j < LOG; j++) if ((k >> j) & 1) u = up[u][j];
    return u;
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    u = jump(u, dep[u] - dep[v]);
    if (u == v) return u;
    for (int j = LOG - 1; j >= 0; j--)
        if (up[u][j] != up[v][j]) u = up[u][j], v = up[v][j];
    return up[u][0];
}

int dist(int u, int v) { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
// Deep trees (n ~ 1e6): recursion may overflow, use an iterative BFS order.
