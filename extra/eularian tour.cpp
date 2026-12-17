void tour(int v , int b)
{
	if(b == 0) M[v] = 1 ; 
	while( adj[v][b] .size())
	{
		auto k = adj[v][b].back() ; int u = k.X , id = k.Y ;  
		adj[v][b].pop_back() ; 
		if(mark[id] == 0)
		{
			mark[id]  = 1 ; 
			tour(u , 1 -  b) ; 
		}
	}
	ans.pb(v) ;  
	a.pb({v , b}) ; 
}
// ^ special version (alternates between 2 edge lists, b = 0/1).
// General Hierholzer, undirected; edges get ids 0..m-1:
vector<pii> g[maxn]; bool used[maxn]; vector<int> eul;   // g[v] = {to, id}
void euler(int v) {
	while (!g[v].empty()) {
		auto [u, id] = g[v].back(); g[v].pop_back();
		if (!used[id]) used[id] = 1, euler(u);
	}
	eul.pb(v);
}
/* USAGE: g[a].pb({b, i}); g[b].pb({a, i}); euler(start); reverse(eul).
   Exists (connected edges): circuit iff all degrees even; path iff
   exactly 2 odd -> start at one of them. Check eul.size() == m + 1.
   Directed: g[a].pb({b, i}) only, circuit iff in = out everywhere;
   path: start has out = in + 1. */
