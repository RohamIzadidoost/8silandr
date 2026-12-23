// Topological Sort (Kahn's Algorithm) | O(V + E)
// - Uses template global N, pb, sz(x). 1-indexed. Returns true iff DAG (order stored in `ord`).
// - Replace queue with priority_queue<int, vector<int>, greater<int>> for lex-smallest order.
vector<int> adj[N], ord;
int indeg[N];

bool topo(int n) {
    ord.clear();
    queue<int> q;
    for (int i = 1; i <= n; i++) if (!indeg[i]) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        ord.pb(u);
        for (int v : adj[u]) if (!--indeg[v]) q.push(v);
    }
    return sz(ord) == n;
}
