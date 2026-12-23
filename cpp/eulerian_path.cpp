// Eulerian Path / Circuit (Iterative Hierholzer) | O(V + E)
// - Uses template pii, pb, all(x), sz(x).
// - directed = true for directed graph, false for undirected. add_edge(u, v, id): id in [0..m-1].
// - solve(n, m): returns {vertex_path, edge_id_path}; empty if no Eulerian path exists.
// - For circuit only: additionally check vpath.front() == vpath.back().
struct EulerPath {
    bool directed;
    vector<vector<pii>> adj;
    vector<int> in, out, ptr, vpath, epath;
    vector<bool> used;

    EulerPath(int n, int m, bool dir)
        : directed(dir), adj(n + 1), in(n + 1), out(n + 1), ptr(n + 1), used(m) {}

    void add_edge(int u, int v, int id) {
        adj[u].pb({v, id}); out[u]++; in[v]++;
        if (!directed) { adj[v].pb({u, id}); out[v]++; in[u]++; }
    }

    pair<vector<int>, vector<int>> solve(int n, int m) {
        int start = -1, c_out = 0, c_in = 0, odd = 0;
        for (int i = 1; i <= n; i++) {
            if (directed) {
                if (out[i] - in[i] == 1) start = i, c_out++;
                else if (in[i] - out[i] == 1) c_in++;
                else if (in[i] != out[i]) return {{}, {}};
                if (start == -1 && out[i] > 0) start = i;
            } else {
                if (out[i] & 1) start = i, odd++;
                if (start == -1 && out[i] > 0) start = i;
            }
        }
        if ((directed && (c_out > 1 || c_in > 1)) || (!directed && odd > 2)) return {{}, {}};
        if (m == 0) return {{1}, {}};
        vector<pii> st = {{start, -1}};
        while (!st.empty()) {
            int u = st.back().first;
            while (ptr[u] < sz(adj[u]) && used[adj[u][ptr[u]].second]) ptr[u]++;
            if (ptr[u] == sz(adj[u])) {
                vpath.pb(u);
                if (st.back().second != -1) epath.pb(st.back().second);
                st.pop_back();
            } else {
                auto [v, id] = adj[u][ptr[u]++];
                used[id] = true;
                st.pb({v, id});
            }
        }
        if (sz(epath) != m) return {{}, {}};
        reverse(all(vpath));
        reverse(all(epath));
        return {vpath, epath};
    }
};
