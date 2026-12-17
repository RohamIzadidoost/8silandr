//floyd-warshall O(n^3), 1-indexed. After: dis[v][v] < 0 <=> v on a negative cycle
ll dis[N][N];
memset(dis, 63, sizeof dis);   // 0x3f.. ~4.5e18: two of them still fit in ll
for (int i = 0; i < N; i++) dis[i][i] = 0;
//be ezaye har edge dis[v][u] = w  (min with existing for multi-edges)
for (int k = 1; k <= n; k++)
  for (int v = 1; v <= n; v++)
    for (int u = 1; u <= n; u++)
      dis[v][u] = min(dis[v][u], dis[v][k] + dis[k][u]);

//bellman-ford O(nm), negative weights. false <=> negative cycle reachable from s
struct Edge { int u, v; ll w; };
vector<Edge> edges; ll bd[N];
bool bellman(int s, int n) {
  fill(bd, bd + n + 1, LLONG_MAX); bd[s] = 0;
  for (int step = 1; step <= n; step++) {
    bool any = false;
    for (auto [u, v, w] : edges)
      if (bd[u] != LLONG_MAX && bd[u] + w < bd[v]) {
        if (step == n) return false;          // still relaxing after n-1 rounds
        bd[v] = bd[u] + w; any = true;
      }
    if (!any) break;
  }
  return true;
}
// Vertices with dist -inf: run n more rounds, mark every v relaxed + all reachable.

//kruskal O(m log m), needs DSU (dsu.cpp). e = {w, u, v}
ll kruskal(int n, vector<array<ll, 3>> e) {
  sort(e.begin(), e.end());
  DSU d(n + 1); ll ans = 0;
  for (auto [w, u, v] : e) if (d.unite(u, v)) ans += w;   // no cycle
  return ans;
}

//prim O(m log n), 0-indexed, connected graph; adj[v] = {u, w}. Returns MST weight
int d[N]; bool in_tree[N];
ll prim() {
  fill(d, d + n, inf); fill(in_tree, in_tree + n, false);
  d[0] = 0;
  set<pair<int, int>> s; s.insert({0, 0});
  ll res = 0;
  while (!s.empty()) {
    int v = s.begin()->second;
    s.erase(s.begin());
    in_tree[v] = true; res += d[v];    // FIX: never touch tree vertices again
    for (auto p : adj[v]) {
      int u = p.first, w = p.second;
      if (!in_tree[u] && d[u] > w) {
        s.erase({d[u], u});
        d[u] = w;
        s.insert({d[u], u});
      }
    }
  }
  return res;
}
// Dense graph (m ~ n^2): O(n^2) prim without the set is faster.
