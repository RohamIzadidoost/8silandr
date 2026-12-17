// Dijkstra, non-negative weights. O((n + m) log n).
vector<pair<int, ll>> adj[maxn];         // {to, w}
ll d[maxn]; int par[maxn];
void dijkstra(int s, int n) {
    fill(d, d + n, LLONG_MAX); fill(par, par + n, -1);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    d[s] = 0; pq.push({0, s});
    while (!pq.empty()) {
        auto [dv, v] = pq.top(); pq.pop();
        if (dv != d[v]) continue;        // stale entry
        for (auto [u, w] : adj[v])
            if (d[v] + w < d[u]) d[u] = d[v] + w, par[u] = v, pq.push({d[u], u});
    }
}
// Path to t: follow par[] from t until -1, then reverse.
// 0-1 BFS: deque, push_front for w=0, push_back for w=1. O(n + m).
