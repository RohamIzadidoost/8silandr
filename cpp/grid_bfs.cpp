// Multi-Source Grid BFS + Path Reconstruction | O(NM)
// - 0-indexed grid g[0..n-1][0..m-1], wall char `w`.
// - Pass one or multiple start cells `st`. p[x][y] stores incoming direction index in "UDLR".
const int N = 1005, INF = 1e9;
int n, m, d[N][N], p[N][N];
char g[N][N];
int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
string dir_c = "UDLR";

void bfs_grid(const vector<pair<int, int>> &st, char w = '#') {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) d[i][j] = INF, p[i][j] = -1;
    queue<pair<int, int>> q;
    for (auto [x, y] : st)
        if (g[x][y] != w && d[x][y] == INF) d[x][y] = 0, q.push({x, y});
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        for (int k = 0; k < 4; k++) {
            int nx = x + dr[k], ny = y + dc[k];
            if (nx >= 0 && nx < n && ny >= 0 && ny < m && g[nx][ny] != w && d[nx][ny] == INF)
                d[nx][ny] = d[x][y] + 1, p[nx][ny] = k, q.push({nx, ny});
        }
    }
}

string get_bfs_path(int x, int y) {
    if (d[x][y] == INF) return "";
    string res;
    while (p[x][y] != -1) {
        int k = p[x][y];
        res.push_back(dir_c[k]);
        x -= dr[k]; y -= dc[k];
    }
    reverse(res.begin(), res.end());
    return res;
}
