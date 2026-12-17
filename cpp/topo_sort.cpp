// Topological Sort (Kahn's Algorithm) | O(V + E)
// - 1-indexed. Returns true iff graph is a DAG (no cycle); order stored in `ord`.
// - Replace queue with priority_queue<int, vector<int>, greater<int>> for lex-smallest order.
const int N = 2e5 + 5;
vector<int> adj[N], ord;
int indeg[N];

bool topo(int n) {
    ord.clear();
    queue<int> q;
    for (int i = 1; i <= n; i++) if (!indeg[i]) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        ord.push_back(u);
        for (int v : adj[u]) if (!--indeg[v]) q.push(v);
    }
    return (int)ord.size() == n;
}
