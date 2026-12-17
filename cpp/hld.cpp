int sz[maxn], h[maxn], par[maxn], bc[maxn], st[maxn], hd[maxn], cnt;
vector<int> adj[maxn], t; vector<pii> path;
void predfs(int v , int p){
	sz[v] = 1 ; if(p != -1) h[v] = h[p] + 1; par[v] = p ; 
	for(auto u : adj[v]){
		if(u != p){
			predfs(u , v) ;
			if(bc[v] == -1 || sz[u] > sz[bc[v]]) bc[v] = u ; 
			sz[v] += sz[u] ; 
		}
	}
}
void dfs(int v , int p , int id){
	t.pb(v) ; 
	st[v] = cnt ; 
	cnt++ ; 
	if(id) hd[v] = v ; 
	else hd[v] = hd[p] ; 
	if(bc[v] != -1){
		dfs(bc[v] , v , 0) ; 
	}
	for(auto u : adj[v]) {
		if(u != p && u != bc[v]) dfs(u , v , 1) ;
	}
}
void getp(int v){
	while(v != -1){
		path.pb({st[hd[v]] , st[v] + 1}) ; 
		v = par[hd[v]] ; 
	}
}
// Path u-v as half-open ranges [l, r) of positions st[] (O(log n) ranges)
void getpath(int u, int v) {
	path.clear();
	while (hd[u] != hd[v]) {
		if (h[hd[u]] < h[hd[v]]) swap(u, v);
		path.pb({st[hd[u]], st[u] + 1});
		u = par[hd[u]];
	}
	if (h[u] > h[v]) swap(u, v);     // now u = lca(u, v)
	path.pb({st[u], st[v] + 1});      // values on EDGES: use st[u] + 1
}
/* USAGE in main:
	memset(bc, -1, sizeof bc);        // MUST: heavy child = -1
	predfs(root, -1); dfs(root, -1, 1);
	// base array for the segment tree: b[st[v]] = val[v]  (t[i] = node at pos i)
	getpath(u, v); for (auto [l, r] : path) seg.query(l, r - 1);
	// subtree of v = positions [st[v], st[v] + sz[v] - 1]
	// getp(v) = path v -> root only. Edge value -> store it on the child.
   Total O(log^2 n) per path query. */
