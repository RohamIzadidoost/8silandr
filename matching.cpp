// Hopcroft-Karp: max bipartite matching, O(E sqrt V).
// Left 0..n-1, right 0..m-1. mL[u] = right partner of u (-1 = free).
struct HK {
    int n, m; vector<vector<int>> g; vector<int> mL, mR, d;
    HK(int n, int m) : n(n), m(m), g(n), mL(n, -1), mR(m, -1), d(n) {}
    void add(int u, int v) { g[u].pb(v); }
    bool bfs() {
        queue<int> q; bool found = false;
        for (int u = 0; u < n; u++) if (mL[u] < 0) d[u] = 0, q.push(u); else d[u] = -1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : g[u]) {
                int w = mR[v];
                if (w < 0) found = true;
                else if (d[w] < 0) d[w] = d[u] + 1, q.push(w);
            }
        }
        return found;
    }
    bool dfs(int u) {
        for (int v : g[u]) {
            int w = mR[v];
            if (w < 0 || (d[w] == d[u] + 1 && dfs(w))) { mL[u] = v; mR[v] = u; return true; }
        }
        d[u] = -1; return false;
    }
    int run() { int r = 0; while (bfs()) for (int u = 0; u < n; u++) if (mL[u] < 0 && dfs(u)) r++; return r; }
};
/* Konig: min vertex cover = max matching; max independent set = n + m - matching.
   Cover: from free LEFT vertices walk alternating paths (left->right by any
   edge, right->left by matching edge); cover = unvisited left + visited right.
   Min path cover in DAG = n - matching (split v into v_out (left), v_in (right)). */

// Hungarian: min-cost assignment. a is 1-indexed (n+1) x (m+1), n <= m.
// Returns min cost; ans[i] = column assigned to row i. O(n^2 m). Max: negate.
ll hungarian(const vector<vector<ll>>& a, int n, int m, vector<int>& ans) {
    const ll INF = LLONG_MAX / 4;
    vector<ll> u(n + 1), v(m + 1); vector<int> p(m + 1), way(m + 1);
    for (int i = 1; i <= n; i++) {
        p[0] = i; int j0 = 0;
        vector<ll> minv(m + 1, INF); vector<char> used(m + 1, 0);
        do {
            used[j0] = 1; int i0 = p[j0], j1 = 0; ll delta = INF;
            for (int j = 1; j <= m; j++) if (!used[j]) {
                ll cur = a[i0][j] - u[i0] - v[j];
                if (cur < minv[j]) minv[j] = cur, way[j] = j0;
                if (minv[j] < delta) delta = minv[j], j1 = j;
            }
            for (int j = 0; j <= m; j++)
                if (used[j]) u[p[j]] += delta, v[j] -= delta; else minv[j] -= delta;
            j0 = j1;
        } while (p[j0] != 0);
        do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
    }
    ans.assign(n + 1, 0);
    for (int j = 1; j <= m; j++) if (p[j]) ans[p[j]] = j;
    return -v[0];
}
