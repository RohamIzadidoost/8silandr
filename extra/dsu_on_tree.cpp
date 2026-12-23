// DSU on Tree (Sack / Small-to-Large) | O(N log N)
// - Uses template global N. Uses `sub[]` instead of `sz[]` (avoids #define sz(x)).
// - Usage: dfs_sz(1, 0); dfs_sack(1, 0, false);
// - Customize upd(u, delta) [delta = +1 or -1] and save answer at `ans[u] = ...`.
vector<int> adj[N];
int sub[N], heavy[N], tin[N], tout[N], flat[N], timer;
int col[N], cnt[N], distinct_cnt, ans[N];

void dfs_sz(int u, int p) {
    tin[u] = ++timer; flat[timer] = u;
    sub[u] = 1; heavy[u] = 0;
    for (int v : adj[u]) if (v != p) {
        dfs_sz(v, u);
        sub[u] += sub[v];
        if (sub[v] > sub[heavy[u]]) heavy[u] = v;
    }
    tout[u] = timer;
}

void upd(int u, int d) { // example: count distinct colors in subtree
    if (d == 1 && cnt[col[u]]++ == 0) distinct_cnt++;
    if (d == -1 && --cnt[col[u]] == 0) distinct_cnt--;
}

void dfs_sack(int u, int p, bool keep) {
    for (int v : adj[u]) if (v != p && v != heavy[u]) dfs_sack(v, u, false);
    if (heavy[u]) dfs_sack(heavy[u], u, true);
    for (int v : adj[u]) if (v != p && v != heavy[u])
        for (int t = tin[v]; t <= tout[v]; t++) upd(flat[t], 1);
    upd(u, 1);
    ans[u] = distinct_cnt; // record answer for subtree of u here
    if (!keep)
        for (int t = tin[u]; t <= tout[u]; t++) upd(flat[t], -1);
}
