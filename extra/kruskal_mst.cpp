// DSU (Union-Find) + Kruskal MST | O(E log E)
// - Uses `siz` instead of `sz` (avoids clash with template #define sz(x)).
// - kruskal(n, edges): returns {mst_weight, used_edge_ids}; connected iff sz(used) == n - 1.
struct DSU {
    int comps;
    vector<int> p, siz;
    DSU(int n) : comps(n), p(n + 1), siz(n + 1, 1) { iota(all(p), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (siz[a] < siz[b]) swap(a, b);
        p[b] = a; siz[a] += siz[b]; comps--;
        return true;
    }
};

struct KEdge { int u, v; ll w; int id; };

pair<ll, vector<int>> kruskal(int n, vector<KEdge> edges) {
    sort(all(edges), [](const KEdge &a, const KEdge &b) { return a.w < b.w; });
    DSU dsu(n);
    ll total = 0;
    vector<int> used;
    for (auto &e : edges)
        if (dsu.unite(e.u, e.v)) total += e.w, used.pb(e.id);
    return {total, used};
}
