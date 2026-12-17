// Bellman-Ford (Shortest Path, -INF Propagation & Negative Cycle Extraction) | O(VE)
// - 1-indexed vertices, supports negative edge weights.
// - bellman(s, n): fills d[1..n]; INF = unreachable, -INF = affected by a neg cycle.
//   Returns true iff NO negative cycle is reachable from s.
// - find_neg_cycle(n): returns vertices of ANY negative cycle in the graph (empty if none).
const int N = 2505;
const ll INF = 1e17;
struct Edge { int u, v; ll w; };
vector<Edge> edges;
ll d[N];
int par[N];

bool bellman(int s, int n) {
    fill(d, d + n + 1, INF);
    fill(par, par + n + 1, -1);
    d[s] = 0;
    for (int i = 1; i < n; i++) {
        bool ch = false;
        for (auto [u, v, w] : edges)
            if (d[u] < INF && d[u] + w < d[v])
                d[v] = max(-INF, d[u] + w), par[v] = u, ch = true;
        if (!ch) return true;
    }
    bool ok = true;
    for (int i = 0; i < n; i++)
        for (auto [u, v, w] : edges)
            if (d[u] < INF && (d[u] == -INF || d[u] + w < d[v]))
                d[v] = -INF, ok = false;
    return ok;
}

vector<int> find_neg_cycle(int n) {
    vector<ll> dist(n + 1, 0);
    vector<int> p(n + 1, -1);
    int x = -1;
    for (int i = 0; i < n; i++) {
        x = -1;
        for (auto [u, v, w] : edges)
            if (dist[u] + w < dist[v]) dist[v] = max(-INF, dist[u] + w), p[v] = u, x = v;
    }
    if (x == -1) return {};
    for (int i = 0; i < n; i++) x = p[x];
    vector<int> cyc;
    for (int v = x; ; v = p[v]) {
        cyc.push_back(v);
        if (v == x && cyc.size() > 1) break;
    }
    reverse(cyc.begin(), cyc.end());
    return cyc;
}
