// DSU (Union-Find) + Kruskal MST | O(E log E)
// - DSU: path compression + union by size, O(alpha(N)) per op. Tracks component count `comps`.
// - kruskal(n, edges): returns {mst_weight, used_edge_ids}; connected iff used.size() == n - 1.
struct DSU {
    int comps;
    vector<int> p, sz;
    DSU(int n) : comps(n), p(n + 1), sz(n + 1, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b]; comps--;
        return true;
    }
};

struct KEdge { int u, v; ll w; int id; };

pair<ll, vector<int>> kruskal(int n, vector<KEdge> edges) {
    sort(edges.begin(), edges.end(), [](const KEdge &a, const KEdge &b) { return a.w < b.w; });
    DSU dsu(n);
    ll total = 0;
    vector<int> used;
    for (auto &e : edges)
        if (dsu.unite(e.u, e.v)) total += e.w, used.push_back(e.id);
    return {total, used};
}
