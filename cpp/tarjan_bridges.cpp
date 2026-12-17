// Tarjan Bridges & Articulation Points (Cut Vertices) | O(V + E)
// - Handles parallel edges (tracks parent edge id `pe`), self-loops, and disconnected graphs.
// - Edges are 0..m-1, vertices are 1..n. Call reset_tarjan(n, m) between test cases.
const int N = 2e5 + 5, M = 4e5 + 5;
vector<pair<int, int>> adj[N];
int tin[N], low[N], timer;
bool is_cut[N], is_bridge[M];

void add_edge(int u, int v, int id) {
    adj[u].push_back({v, id});
    adj[v].push_back({u, id});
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
