// Floyd-Warshall All-Pairs Shortest Path | O(V^3)
// - Uses template INF = 1e16 and local FN = 505 (2D matrix cannot use global N = 1e6+7).
// - 1-indexed. Add edges with: d[u][v] = min(d[u][v], w); (handles parallel edges).
// - Negative cycle exists iff d[i][i] < 0 after floyd(n).
const int FN = 505;
ll d[FN][FN];

void init_floyd(int n) {
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) d[i][j] = (i == j ? 0 : INF);
}

void floyd(int n) {
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++) if (d[i][k] < INF)
            for (int j = 1; j <= n; j++) if (d[k][j] < INF)
                d[i][j] = min(d[i][j], max(-INF, d[i][k] + d[k][j]));
}
