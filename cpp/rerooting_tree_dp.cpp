// Rerooting Tree DP (Up-Down DP without Division/Inverse) | O(N)
// - Uses template global N, ll, pb, sz(x). Customize ID, mrg(a, b) & up_edge(x).
// - Example computes max distance from every node to any other node.
// - Usage: dfs1(1, 0); dfs2(1, 0, ID); -> result for each node u is in ans[u].
const int N = 2e5 + 5;    // template N if it has one
vector<int> adj[N];
ll dp[N], ans[N];
const ll ID = 0;

ll mrg(ll a, ll b) { return max(a, b); }
ll up_edge(ll x) { return x + 1; }

void dfs1(int u, int p) {
    dp[u] = ID;
    for (int v : adj[u]) if (v != p) {
        dfs1(v, u);
        dp[u] = mrg(dp[u], up_edge(dp[v]));
    }
}

void dfs2(int u, int p, ll from_p) {
    ans[u] = mrg(dp[u], from_p);
    vector<int> ch;
    for (int v : adj[u]) if (v != p) ch.pb(v);
    int k = sz(ch);
    vector<ll> pre(k + 1, ID), suf(k + 1, ID);
    for (int i = 0; i < k; i++) pre[i + 1] = mrg(pre[i], up_edge(dp[ch[i]]));
    for (int i = k - 1; i >= 0; i--) suf[i] = mrg(suf[i + 1], up_edge(dp[ch[i]]));
    for (int i = 0; i < k; i++)
        dfs2(ch[i], u, up_edge(mrg(from_p, mrg(pre[i], suf[i + 1]))));
}
