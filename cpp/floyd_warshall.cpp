// Floyd-Warshall All-Pairs Shortest Path | O(V^3)
// - 1-indexed. Always add edges with: d[u][v] = min(d[u][v], w); (handles parallel edges).
// - Negative cycle exists iff d[i][i] < 0 after floyd(n).
// - Safe with negative weights (d[i][k] < INF && d[k][j] < INF prevents fake relaxations).
const int N = 505;
const ll INF = 1e17;
ll d[N][N];

void init_floyd(int n) {
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            d[i][j] = (i == j ? 0 : INF);
}

void floyd(int n) {
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++) if (d[i][k] < INF)
            for (int j = 1; j <= n; j++) if (d[k][j] < INF)
                d[i][j] = min(d[i][j], max(-INF, d[i][k] + d[k][j]));
}
