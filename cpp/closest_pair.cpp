#include<bits/stdc++.h>
using namespace std;

const int N = 3e5 + 9;
#define x first
#define y second
long long dist2(pair<int, int> a, pair<int, int> b) {
	return 1LL * (a.x - b.x) * (a.x - b.x) + 1LL * (a.y - b.y) * (a.y - b.y);
}
// returns indices {i, j} of the closest pair. O(n log n): strip of width d
// around the sweep line, points in the strip kept in a set ordered by y.
pair<int, int> closest_pair(vector<pair<int, int>> a) {
	int n = a.size();
	assert(n >= 2);
	vector<pair<pair<int, int>, int>> p(n);
	for (int i = 0; i < n; i++) p[i] = {a[i], i};
	sort(p.begin(), p.end());
	set<pair<long long, int>> s;                    // {y, index in p}
	long long ans = LLONG_MAX;
	pair<int, int> ret;
	for (int r = 0, l = 0; r < n; r++) {
		long long d = ans == LLONG_MAX ? LLONG_MAX / 4 : (long long)sqrtl(ans) + 1;
		while ((long long)p[r].x.x - p[l].x.x >= d) s.erase({p[l].x.y, l}), l++;
		for (auto it = s.lower_bound({p[r].x.y - d, -1}); it != s.end() && it->first <= p[r].x.y + d; it++) {
			long long nw = dist2(p[it->second].x, p[r].x);
			if (nw < ans) ans = nw, ret = {p[it->second].y, p[r].y};
		}
		s.insert({p[r].x.y, r});
	}
	return ret;
}
int32_t main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	int n; cin >> n;
	vector<pair<int, int>> p(n);
	for (int i = 0; i < n; i++) cin >> p[i].x >> p[i].y;
	pair<int, int> z = closest_pair(p);
	if (z.x > z.y) swap(z.x, z.y);
	cout << z.x << ' ' << z.y << ' ' << fixed << setprecision(6) << sqrtl(dist2(p[z.x], p[z.y])) << '\n';
  return 0;
}