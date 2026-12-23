// Dinic Max-Flow & Min-Cut | O(V^2 E), Unit: O(E sqrt(V))
// - Assumes template: ll, pb, all(x), sz(x), INF = 1e16. Uses S/T (avoids #define s second).
// - Undirected edge: call add_edge(u, v, cap) and add_edge(v, u, cap) separately.
// - Flow on original edge id (even): edges[id^1].cap (edges[id^1].to -> edges[id].to).
// - Min-Cut after solve(): S-side = {u : level[u] != -1}; cut if level[u] != -1 && level[v] == -1.
struct Dinic {
    struct Edge { int to; ll cap; };
    vector<Edge> edges;
    vector<vector<int>> adj;
    vector<int> level, ptr;

    Dinic(int n) : adj(n + 1), level(n + 1), ptr(n + 1) {}

    void add_edge(int u, int v, ll cap) {
        adj[u].pb(sz(edges)); edges.pb({v, cap});
        adj[v].pb(sz(edges)); edges.pb({u, 0});
    }

    bool bfs(int S, int T) {
        fill(all(level), -1);
        queue<int> q;
        level[S] = 0; q.push(S);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int id : adj[u])
                if (edges[id].cap > 0 && level[edges[id].to] == -1)
                    level[edges[id].to] = level[u] + 1, q.push(edges[id].to);
        }
        return level[T] != -1;
    }

    ll dfs(int u, int T, ll pushed) {
        if (!pushed || u == T) return pushed;
        for (int &cid = ptr[u]; cid < sz(adj[u]); cid++) {
            int id = adj[u][cid], v = edges[id].to;
            if (level[v] != level[u] + 1 || !edges[id].cap) continue;
            if (ll tr = dfs(v, T, min(pushed, edges[id].cap))) {
                edges[id].cap -= tr;
                edges[id ^ 1].cap += tr;
                return tr;
            }
        }
        return 0;
    }

    ll solve(int S, int T) {
        ll flow = 0;
        while (bfs(S, T)) {
            fill(all(ptr), 0);
            while (ll pushed = dfs(S, T, INF)) flow += pushed;
        }
        return flow;
    }

    void clear() {
        edges.clear();
        for (auto &v : adj) v.clear();
    }
};
// Matching recovery (left 1..nl, unit caps): forward edge u->v is used iff edges[id].cap == 0.
