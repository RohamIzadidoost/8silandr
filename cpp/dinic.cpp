// Dinic Max-Flow & Min-Cut | O(V^2 E), Unit: O(E sqrt(V))
// - Keep solve() return type as ll (avoids int overflow on large capacities).
// - Undirected edge: call add_edge(u, v, cap) and add_edge(v, u, cap) separately.
// - Flow on original edge id (even): edges[id^1].cap (u = edges[id^1].to -> v = edges[id].to).
// - Min-Cut after solve(): S-side = {u : level[u] != -1}; cut edge if level[u] != -1 && level[v] == -1.
struct Dinic {
    static constexpr ll INF = 1e16;
    struct Edge { int to; ll cap; };
    vector<Edge> edges;
    vector<vector<int>> adj;
    vector<int> level, ptr;

    Dinic(int n) : adj(n + 1), level(n + 1), ptr(n + 1) {}

    void add_edge(int u, int v, ll cap) {
        adj[u].push_back(edges.size()); edges.push_back({v, cap});
        adj[v].push_back(edges.size()); edges.push_back({u, 0});
    }

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int id : adj[u])
                if (edges[id].cap > 0 && level[edges[id].to] == -1) {
                    level[edges[id].to] = level[u] + 1;
                    q.push(edges[id].to);
                }
        }
        return level[t] != -1;
    }

    ll dfs(int u, int t, ll pushed) {
        if (!pushed || u == t) return pushed;
        for (int &cid = ptr[u]; cid < (int)adj[u].size(); cid++) {
            int id = adj[u][cid], v = edges[id].to;
            if (level[v] != level[u] + 1 || !edges[id].cap) continue;
            if (ll tr = dfs(v, t, min(pushed, edges[id].cap))) {
                edges[id].cap -= tr;
                edges[id ^ 1].cap += tr;
                return tr;
            }
        }
        return 0;
    }

    ll solve(int s, int t) {
        ll flow = 0;
        while (bfs(s, t)) {
            fill(ptr.begin(), ptr.end(), 0);
            while (ll pushed = dfs(s, t, INF)) flow += pushed;
        }
        return flow;
    }

    void clear() {
        edges.clear();
        for (auto &v : adj) v.clear();
    }
};
// Matching recovery (left 1..nl): forward edge id u->v (u in left) is used iff edges[id].cap == 0
// (unit caps). Max flow with int caps: INF must exceed any single path capacity.
