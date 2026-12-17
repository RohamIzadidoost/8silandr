//harki mesle i khodesh 2 * i notesh 2 * i + 1 he
//yale u -> v yani agar u yek baseh v ham bayad yek bashe
vector<int> out[maxn * 2] , in[maxn * 2] , topol , adj[maxn];
 
bool visited[maxn * 2];
 
int color[maxn * 2] , c , val[maxn] , r[maxn] ;
 
void add_edge(int v , int u)
{
	out[v].pb(u);
	in[u].pb(v);
}
 
void dfs(int v)
{
	visited[v] = 1;
	for(auto u : out[v])
		if(!visited[u])
			dfs(u);
	topol.pb(v);
}
 
void sfd(int v)
{
	visited[v] = 1;
	color[v] = c;
	for(auto u : in[v])
		if(!visited[u])
			sfd(u);
}
// variables 1..m: node 2i = "x_i", node 2i+1 = "NOT x_i"; negation = x ^ 1
bool two_sat(int m) {
	for (int i = 0; i < 2 * m + 2; i++) if (!visited[i]) dfs(i);
	reverse(topol.begin(), topol.end());
	memset(visited, 0, sizeof visited);
	for (int v : topol) if (!visited[v]) sfd(v), c++;   // in topol order!
	for (int i = 1; i <= m; i++) {
		if (color[2 * i] == color[2 * i + 1]) return false;
		val[i] = color[2 * i] > color[2 * i + 1];       // 1 = x_i true
	}
	return true;
}
/* USAGE (a, b are nodes: 2i or 2i+1):
   a OR b      : add_edge(a ^ 1, b), add_edge(b ^ 1, a)
   a -> b      : add_edge(a, b), add_edge(b ^ 1, a ^ 1)
   a must hold : add_edge(a ^ 1, a)
   a XOR b     : (a OR b) and (!a OR !b);   a == b: (a -> b) and (b -> a)
   if (!two_sat(m)) cout << "NO"; else answer is val[1..m].
   At most one of a set: prefix-variable trick, O(k) clauses. */
