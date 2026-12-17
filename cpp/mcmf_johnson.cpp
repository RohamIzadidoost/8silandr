// Min-Cost Max-Flow (Johnson Potentials + Auto SPFA) | O(F * E log V)
// - Keep INF = 1e16 (NOT 1e18) to avoid overflow in potential/cost arithmetic.
// - Undirected edge: call add_edge(u, v, cap, cost) & add_edge(v, u, cap, cost) separately
//   (NEVER put cap on the reverse edge, its cost is -cost).
// - spfa_init assumes NO initial negative cycles (always safe on DAGs / bipartite graphs).
// - Flow used on edge e: check e.flow > 0.
// solve(s, t, flow_lim, cost_lim, stop_pos) -> {flow, cost}:
//   solve(s, t)                             : max-flow with min-cost
//   solve(s, t, K)                          : up to K flow with min-cost (check flow == K)
//   solve(s, t, MCMF::INF, B)               : max-flow with total cost <= B (budget limit)
//   solve(s, t, MCMF::INF, MCMF::INF, true) : any flow, min-cost (negate w for max-profit; ans = -cost)
//   solve(s, t, K, MCMF::INF, true)         : up to K flow, stop once path_cost >= 0
struct MCMF {
    static constexpr ll INF = 1e16;
    struct Edge { int to, rev; ll cap, flow, cost; };
    int n;
    bool has_neg = false;
    vector<vector<Edge>> adj;
    vector<ll> dist, pot;
    vector<int> pv, pe;

    MCMF(int _n) : n(_n), adj(n + 1), dist(n + 1), pot(n + 1), pv(n + 1), pe(n + 1) {}

    void add_edge(int u, int v, ll cap, ll cost) {
        if (u == v) return;
        if (cost < 0 && cap > 0) has_neg = true;
        adj[u].push_back({v, (int)adj[v].size(), cap, 0, cost});
        adj[v].push_back({u, (int)adj[u].size() - 1, 0, 0, -cost});
    }

    void spfa_init(int s) {
        pot.assign(n + 1, INF);
        vector<bool> inq(n + 1, false);
        queue<int> q;
        pot[s] = 0; q.push(s); inq[s] = true;
        while (!q.empty()) {
            int u = q.front(); q.pop(); inq[u] = false;
            for (const Edge &e : adj[u])
                if (e.cap > 0 && pot[u] + e.cost < pot[e.to]) {
                    pot[e.to] = pot[u] + e.cost;
                    if (!inq[e.to]) q.push(e.to), inq[e.to] = true;
                }
        }
        has_neg = false;
    }

    bool dijkstra(int s, int t) {
        dist.assign(n + 1, INF);
        using P = pair<ll, int>;
        priority_queue<P, vector<P>, greater<P>> pq;
        dist[s] = 0; pq.push({0, s});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d != dist[u]) continue;
            for (int i = 0; i < (int)adj[u].size(); i++) {
                const Edge &e = adj[u][i];
                if (e.cap > 0) {
                    ll nd = d + e.cost + pot[u] - pot[e.to];
                    if (nd < dist[e.to]) {
                        dist[e.to] = nd; pv[e.to] = u; pe[e.to] = i;
                        pq.push({nd, e.to});
                    }
                }
            }
        }
        return dist[t] < INF;
    }

    pair<ll, ll> solve(int s, int t, ll flow_lim = INF, ll cost_lim = INF, bool stop_pos = false) {
        if (has_neg) spfa_init(s);
        ll tot_f = 0, tot_c = 0;
        while (tot_f < flow_lim && dijkstra(s, t)) {
            for (int i = 0; i <= n; i++) if (dist[i] < INF) pot[i] += dist[i];
            ll pc = pot[t];
            if (stop_pos && pc >= 0) break;
            ll push = flow_lim - tot_f;
            for (int v = t; v != s; v = pv[v]) push = min(push, adj[pv[v]][pe[v]].cap);
            if (cost_lim < INF && pc > 0) {
                if (tot_c + pc > cost_lim) break;
                push = min(push, (cost_lim - tot_c) / pc);
            }
            for (int v = t; v != s; v = pv[v]) {
                Edge &e = adj[pv[v]][pe[v]];
                e.cap -= push; e.flow += push;
                adj[v][e.rev].cap += push; adj[v][e.rev].flow -= push;
            }
            tot_f += push;
            tot_c += push * pc;
        }
        return {tot_f, tot_c};
    }
};
