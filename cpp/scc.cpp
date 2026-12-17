vector<pii> adj[maxn]; vector<int> radj[maxn], t;  // adj[v] = {u, w}
int comp[maxn], mark[maxn], cnt = 1;
void sfd(int v , int c)
{
	comp[v] = c ; 
	for(auto u : radj[v])
	{
		if(comp[u] == 0)
		{
			sfd(u , c) ; 
		}
	}
}

void dfs(int v)
{
	mark[v] = 1 ; 
	for(auto u : adj[v])
	{
		if(mark[u.X] == 0 )
		{
			dfs(u.X) ; 
		}
	}
	t.pb(v) ; 
}

void scc(int n) {                   // Kosaraju, O(n + m)
	for (int v = 1; v <= n; v++) if (!mark[v]) dfs(v);
	reverse(t.begin(), t.end());
	for (auto v : t) if (comp[v] == 0) sfd(v, cnt++);
}
/* USAGE: add_edge u->v: adj[u].pb({v, w}); radj[v].pb(u); then scc(n).
   comp[v] in [1, cnt-1], numbered in TOPOLOGICAL order of the
   condensation (comp 1 has no incoming edge from other comps).
   Condensed DAG: for each edge u->v with comp[u] != comp[v].
   Deep graphs (n ~ 1e6): recursion depth = n, may overflow the stack. */
