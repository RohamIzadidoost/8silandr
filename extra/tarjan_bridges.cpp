// Tarjan Bridges & Articulation Points (Cut Vertices) | O(V + E)
// - Uses template global N (1e6+7), pii, pb. Handles parallel edges, self-loops & disconnected graphs.
// - Edges are 0..m-1, vertices are 1..n. Call reset_tarjan(n, m) between test cases.
vector<pii> adj[N];
int tin[N], low[N], timer;
bool is_cut[N], is_bridge[N];

void add_edge(int u, int v, int id) {
    adj[u].pb({v, id});
    adj[v].pb({u, id});
}

void dfs_tarjan(int u, int pe) {
    tin[u] = low[u] = ++timer;
    int ch = 0;
    for (auto [v, id] : adj[u]) {
        if (id == pe) continue;
        if (tin[v]) low[u] = min(low[u], tin[v]);
        else {
            dfs_tarjan(v, id);
            low[u] = min(low[u], low[v]);
            if (low[v] > tin[u]) is_bridge[id] = true;
            if (low[v] >= tin[u] && pe != -1) is_cut[u] = true;
            ch++;
        }
    }
    if (pe == -1 && ch > 1) is_cut[u] = true;
}

void tarjan(int n) {
    for (int i = 1; i <= n; i++) if (!tin[i]) dfs_tarjan(i, -1);
}

void reset_tarjan(int n, int m) {
    timer = 0;
    fill(tin, tin + n + 1, 0);
    fill(is_cut, is_cut + n + 1, false);
    fill(is_bridge, is_bridge + m, false);
    for (int i = 1; i <= n; i++) adj[i].clear();
}
