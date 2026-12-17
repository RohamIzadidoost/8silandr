// Kuhn max matching (unweighted bipartite), O(VE). Left 1..n, adj[v] = right vertices.
// match[v][0] = partner of left v, match[u][1] = partner of right u; k = matching size.
int n, m, k, match[N][2];
vector<int> adj[N];
bool mark[N];

bool dfs (int v) {
  mark[v] = true;
  for (auto u: adj[v])
    if (match[u][1] == -1 || (!mark[match[u][1]] && dfs(match[u][1])))
      return match[match[v][0] = u][1] = v, true;
  return false;
}

memset(match, -1, sizeof match);
while (1) {
  bool b = false;
  memset(mark, 0, sizeof mark);
  for (int v = 1; v <= n; v++) {
    if (match[v][0] == -1 && dfs(v)) {
      b = true;
      ++k;
    }
  }
  if (!b) break;
}
