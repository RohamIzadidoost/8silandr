// Prufer sequence <-> labeled tree, O(n log n), 0..n-1.
// Tree -> sequence: repeatedly remove the smallest leaf and
// write down its neighbour (n - 2 numbers).
vector<int> prufer_code(const vector<vector<int>>& g) {
  int n = g.size();
  vector<int> deg(n), code; vector<bool> del(n, false);
  priority_queue<int, vector<int>, greater<int>> lf;
  for (int i = 0; i < n; i++)
    if ((deg[i] = g[i].size()) == 1) lf.push(i);
  for (int it = 0; it < n - 2; it++) {
    int v = lf.top(); lf.pop(); del[v] = true;
    for (int u : g[v]) if (!del[u]) {
      code.pb(u);
      if (--deg[u] == 1) lf.push(u);
    }
  }
  return code;
}
// Sequence -> tree (returns n - 1 edges).
vector<pii> prufer_decode(const vector<int>& code) {
  int n = code.size() + 2;
  vector<int> deg(n, 1); vector<pii> e;
  for (int x : code) deg[x]++;
  priority_queue<int, vector<int>, greater<int>> lf;
  for (int i = 0; i < n; i++) if (deg[i] == 1) lf.push(i);
  for (int x : code) {
    int v = lf.top(); lf.pop();
    e.pb({v, x});
    if (--deg[x] == 1) lf.push(x);
  }
  int a = lf.top(); lf.pop(); e.pb({a, lf.top()});
  return e;
}
/* FACTS: bijection labeled trees on n vertices <->
   sequences
   of length n-2 over [0, n): Cayley n^(n-2) trees.
   Vertex v appears exactly deg(v) - 1 times.
   # trees with degrees d1..dn = (n-2)! / prod (di - 1)!.
   # labeled forests with k trees where vertices 1..k are
   in different trees = k * n^(n-k-1).
   Graph with k components of sizes s1..sk: # ways to add
   k-1 edges to make it a tree = n^(k-2) * prod si. */
