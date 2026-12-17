// Directional Grid Dijkstra: state = (r, c, dir) | O(NM log(NM))
// - Directions: 0 = Up (-1,0), 1 = Right (0,1), 2 = Down (1,0), 3 = Left (0,-1).
// - Opposite dir = d ^ 2; 90-deg turns = (d + 1) & 3, (d + 3) & 3.
// - Non-negative costs ONLY (move_c, turn_c, rev_c >= 0).
// - solve(sr, sc, sdir, move_c, turn_c, rev_c):
//   * sdir = -1   : start facing any of the 4 directions with cost 0.
//   * sdir = 0..3 : start facing a fixed direction.
//   * rev_c = INF : forbid 180-deg U-turns (pass 2 * turn_c or turn_c to allow).
//   * Fewest turns: solve(sr, sc, -1, 0, 1, INF)
//   * Step + 90-deg turn penalty: solve(sr, sc, sdir, 1, K, 2 * K)
// - get(r, c) / get(r, c, d): min dist to (r, c), or INF if unreachable.
// - get_path(r, c, d = -1): cell path {(sr,sc), ..., (r,c)} (empty if unreachable).
struct GridDirDijkstra {
    static constexpr ll INF = 1e18;
    static constexpr int dr[4] = {-1, 0, 1, 0}, dc[4] = {0, 1, 0, -1};
    int n, m;
    char wall;
    vector<string> g;
    vector<ll> dist;
    vector<int> par;

    GridDirDijkstra(const vector<string> &grid, char w = '#')
        : n(grid.size()), m(grid[0].size()), wall(w), g(grid),
          dist(n * m * 4, INF), par(n * m * 4, -1) {}

    int id(int r, int c, int d) const { return ((r * m + c) << 2) | d; }

    void solve(int sr, int sc, int sdir = -1, ll move_c = 1, ll turn_c = 1, ll rev_c = INF) {
        dist.assign(n * m * 4, INF);
        par.assign(n * m * 4, -1);
        if (g[sr][sc] == wall) return;
        using P = pair<ll, int>;
        priority_queue<P, vector<P>, greater<P>> pq;
        for (int d = 0; d < 4; d++)
            if (sdir == -1 || sdir == d) {
                int s = id(sr, sc, d);
                dist[s] = 0; pq.push({0, s});
            }
        while (!pq.empty()) {
            auto [cd, st] = pq.top(); pq.pop();
            if (cd != dist[st]) continue;
            int d = st & 3, p = st >> 2, r = p / m, c = p % m;
            for (int nd = 0; nd < 4; nd++) {
                int nr = r + dr[nd], nc = c + dc[nd];
                if (nr < 0 || nr >= n || nc < 0 || nc >= m || g[nr][nc] == wall) continue;
                ll add = (nd == d ? 0 : (nd == (d ^ 2) ? rev_c : turn_c));
                if (add >= INF) continue;
                int ns = id(nr, nc, nd);
                if (cd + move_c + add < dist[ns]) {
                    dist[ns] = cd + move_c + add;
                    par[ns] = st;
                    pq.push({dist[ns], ns});
                }
            }
        }
    }

    ll get(int r, int c) const {
        return min({dist[id(r, c, 0)], dist[id(r, c, 1)], dist[id(r, c, 2)], dist[id(r, c, 3)]});
    }

    ll get(int r, int c, int d) const { return dist[id(r, c, d)]; }

    vector<pair<int, int>> get_path(int r, int c, int d = -1) const {
        int cur = -1;
        if (d == -1) {
            ll best = INF;
            for (int k = 0; k < 4; k++)
                if (dist[id(r, c, k)] < best) best = dist[cur = id(r, c, k)];
        } else if (dist[id(r, c, d)] < INF) cur = id(r, c, d);
        vector<pair<int, int>> path;
        for (; cur != -1; cur = par[cur]) {
            int p = cur >> 2;
            path.push_back({p / m, p % m});
        }
        reverse(path.begin(), path.end());
        return path;
    }
};
