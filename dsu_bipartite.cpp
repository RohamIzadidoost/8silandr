//dsu bipartite with rollback (no path compression -> O(log n) root).
// val[v] = parity of v relative to its parent; cnt = # edges that closed an
// ODD cycle. Graph bipartite <=> cnt == 0. Pair with dynamic_connectivity.
int par[N], sz[N], val[N], cnt;
vector<pii> st;

int root (int &v) {                 // moves v to its root, returns parity of v
  int res = 0;
  while (par[v] != v)
    res ^= val[v], v = par[v];
  return res;
}
void mrg (pii e) {
  auto [v, u] = e;
  int r1 = root(v) , r2 = root(u);
  if (v == u) {
    if (r1 == r2) st.pb(pii(-2 , -2)), cnt++;   // odd cycle
    else st.pb(pii(-1 , -1));
    return;
  }
  if (sz[v] < sz[u]) swap(v , u);
  par[u] = v;
  sz[v] += sz[u];
  st.pb(pii(v , u));
  val[u] = r1 ^ r2 ^ 1;
}

void undo() {                       // undo the last mrg
  pii e = st.back(); st.pop_back();
  if(e.F == -1) return;
  if(e.F == -2) return cnt-- , void();
  val[e.S] = 0;
  par[e.S] = e.S;
  sz[e.F] -= sz[e.S];
}
// init: par[i] = i, sz[i] = 1, val[i] = 0, cnt = 0. #define F first, S second.
