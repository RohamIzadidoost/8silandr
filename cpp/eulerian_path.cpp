// Eulerian Path / Circuit (Iterative Hierholzer) | O(V + E)
// - Set directed = true for directed graph, false for undirected graph.
// - add_edge(u, v, id): id in [0..m-1].
// - solve(n, m): returns {vertex_path, edge_id_path}; empty if no Eulerian path exists.
// - For Eulerian circuit only: additionally check vertex_path.front() == vertex_path.back().
struct EulerPath {
    bool directed;
    vector<vector<pair<int, int>>> adj;
    vector<int> in, out, ptr, vpath, epath;
    vector<bool> used;

    EulerPath(int n, int m, bool dir)
        : directed(dir), adj(n + 1), in(n + 1), out(n + 1), ptr(n + 1), used(m) {}

    void add_edge(int u, int v, int id) {
        adj[u].push_back({v, id}); out[u]++; in[v]++;
        if (!directed) { adj[v].push_back({u, id}); out[v]++; in[u]++; }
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
        vector<pair<int, int>> st = {{start, -1}};
        while (!st.empty()) {
            int u = st.back().first;
            while (ptr[u] < (int)adj[u].size() && used[adj[u][ptr[u]].second]) ptr[u]++;
            if (ptr[u] == (int)adj[u].size()) {
                vpath.push_back(u);
                if (st.back().second != -1) epath.push_back(st.back().second);
                st.pop_back();
            } else {
                auto [v, id] = adj[u][ptr[u]++];
                used[id] = true;
                st.push_back({v, id});
            }
        }
        if ((int)epath.size() != m) return {{}, {}};
        reverse(vpath.begin(), vpath.end());
        reverse(epath.begin(), epath.end());
        return {vpath, epath};
    }
};
