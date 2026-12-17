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
