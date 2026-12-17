// Bridges, articulation points, vertex-biconnected components. O(n + m).
// g[v] = {to, edge id}; multi-edges OK (we skip the parent EDGE, not vertex).
vector<pii> g[maxn]; int tin[maxn], low[maxn], timer_;
bool is_bridge[maxn], is_cut[maxn];     // is_bridge[edge id]: size >= m!
vector<int> stk; vector<vector<int>> bcc; // blocks (vertex sets)
void dfs_br(int v, int pe) {
    tin[v] = low[v] = ++timer_; stk.pb(v);
    int ch = 0;
    for (auto [u, id] : g[v]) {
        if (id == pe) continue;
        if (tin[u]) { low[v] = min(low[v], tin[u]); continue; }
        dfs_br(u, id); ch++;
        low[v] = min(low[v], low[u]);
        if (low[u] > tin[v]) is_bridge[id] = 1;
        if (low[u] >= tin[v]) {
            if (pe != -1) is_cut[v] = 1;
            bcc.pb({v});                  // pop the block below edge v-u
            while (true) { int w = stk.back(); stk.pop_back(); bcc.back().pb(w); if (w == u) break; }
        }
    }
    if (pe == -1 && ch > 1) is_cut[v] = 1;
    if (pe == -1) stk.pop_back();
}
/* USAGE: g[a].pb({b, i}); g[b].pb({a, i});  (i = 0..m-1)
   for (v = 0..n-1) if (!tin[v]) dfs_br(v, -1);
   2-edge-connected comps: DFS/DSU over NON-bridge edges; bridge tree =
   those comps + bridges.  Block-cut tree: node per block + per cut vertex,
   edge cut-block if the cut vertex is in the block. Isolated vertices
   form no block. Deep graphs: recursion depth n. */
