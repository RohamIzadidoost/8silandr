// int sz[N]; bool mark[N]; char val[N]; vector<int> adj[N];  dfs(1, 'A')
// val[v] = level letter of v in the centroid tree (e.g. CF 321C). Depth <= log2 n.
void Getsz (int v, int p = 0) {
    sz[v] = 1;
    for (auto u: adj[v]) {
        if (u - p && !mark[u]) {
            Getsz(u, v);
            sz[v] += sz[u];
        }
    }
}

int Cen (int v, int Size, int p = 0) {
  for (auto u: adj[v])
        if (u - p && !mark[u] && sz[u] * 2 > Size) 
            return Cen(u, Size, v);
  return v;
}

void dfs (int v, char x) {
    Getsz(v);
    int c = Cen(v, sz[v]);
    val[c] = x;
    mark[c] = true;
    for (auto u: adj[c])
        if (!mark[u]) 
            dfs(u, x + 1);
}
/* Path problems: in dfs(v) after mark[c] = true, dfs from c over !mark nodes
   collecting (dist, ...) per child subtree; combine with earlier subtrees,
   then recurse. Total O(n log n) (x cost of merge).
   Centroid tree: cpar[new centroid] = c of the parent call;
   dist(u, w) = dist(u, c) + dist(c, w) for c = their lowest common centroid. */
