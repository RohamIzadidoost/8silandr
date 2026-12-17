// Convex hull & friends. Needs geometry.cpp (Point,
// sideOf, onSegment). Hulls are CCW, no repeated or
// collinear points.

// Monotone chain, O(n log n). Keep collinear boundary
// points: change `<= 0` to `< 0` (then dedupe the input
// first; all-collinear input gives the line back and
// forth).
template<class P> vector<P> convexHull(vector<P> pts) {
  if (pts.size() <= 1) return pts;
  sort(pts.begin(), pts.end());
  vector<P> h(pts.size() + 1);
  int s = 0, t = 0;
  for (int it = 2; it--; s = --t, reverse(pts.begin(),
                                          pts.end()))
    for (P p : pts) {
      while (t >= s + 2 && h[t - 2].cross(h[t - 1], p) <= 0)
        t--;
      h[t++] = p;
    }
  t -= (t == 2 && h[0] == h[1]);
  return {h.begin(), h.begin() + t};
}
// Farthest pair (rotating calipers), O(n). Input: a hull.
template<class P> array<P, 2> hullDiameter(vector<P> S) {
  int n = S.size(), j = n < 2 ? 0 : 1;
  typedef decltype(S[0].x) T;
  pair<T, array<P, 2>> res({0, {S[0], S[0]}});
  for (int i = 0; i < j; i++)
    for (;; j = (j + 1) % n) {
      res = max(res, {(S[i] - S[j]).dist2(), {S[i], S[j]}});
      P u = S[(j + 1) % n] - S[j], w = S[i + 1] - S[i];
      if (u.cross(w) >= 0)
        break;
    }
  return res.second;
}
// Point in convex hull, O(log n). strict: boundary = out.
template<class P> bool inHull(const vector<P>& l, P p,
                              bool strict = true) {
  int a = 1, b = l.size() - 1, r = !strict;
  if (l.size() < 3)
    return r && onSegment(l[0], l.back(), p);
  if (sideOf(l[0], l[a], l[b]) > 0) swap(a, b);
  if (sideOf(l[0], l[a], p) >= r ||
      sideOf(l[0], l[b], p) <= -r)
    return false;
  while (abs(a - b) > 1) {
    int c = (a + b) / 2;
    (sideOf(l[0], l[c], p) > 0 ? b : a) = c;
  }
  return sgn(l[a].cross(l[b], p)) < r;
}
// Hull vertex with MAX dot(p, dir), O(log n).
// e.g. max of a*x + b*y over points: dir = P(a, b).
template<class P>
int extrVertex(const vector<P>& h, P dir) {
  int n = h.size(), lo = 0, hi = n;
  auto cmp = [&](int i, int j) {
    return sgn(dir.perp().cross(h[i % n] - h[j % n])); };
  auto extr = [&](int i) {
    return cmp(i + 1, i) >= 0 && cmp(i, i - 1 + n) < 0; };
  if (extr(0)) return 0;
  while (lo + 1 < hi) {
    int m = (lo + hi) / 2;
    if (extr(m)) return m;
    int ls = cmp(lo + 1, lo), ms = cmp(m + 1, m);
    bool down = ls < ms || (ls == ms && ls == cmp(lo, m));
    (down ? hi : lo) = m;
  }
  return lo;
}
// Minkowski sum of two CCW hulls, O(n + m).
template<class P> vector<P> minkowski(vector<P> a,
                                      vector<P> b) {
  auto fix = [](vector<P>& v) {   // start at lowest point
    auto lt = [](P p, P q) {
      return tie(p.y, p.x) < tie(q.y, q.x); };
    rotate(v.begin(), min_element(v.begin(), v.end(), lt),
           v.end()); };
  fix(a); fix(b);
  int n = a.size(), m = b.size(), i = 0, j = 0;
  vector<P> r;
  while (i < n || j < m) {
    r.push_back(a[i % n] + b[j % m]);
    auto c = (a[(i + 1) % n] - a[i % n])
             .cross(b[(j + 1) % m] - b[j % m]);
    if (j >= m || (i < n && c > 0)) i++;
    else if (i >= n || c < 0) j++;
    else i++, j++;
  }
  return r;       // may contain collinear points
}
// Closest pair: min SQUARED distance, O(n log n), exact.
ll closestPair(vector<Point<ll>> p) {
  sort(p.begin(), p.end());
  set<pair<ll, ll>> s;            // {y, x} of the strip
  ll best = LLONG_MAX; int j = 0;
  for (auto q : p) {
    ll d = (ll)sqrtl((ld)best) + 1;
    while (q.x - p[j].x >= d)
      s.erase({p[j].y, p[j].x}), j++;
    for (auto it = s.lower_bound({q.y - d, LLONG_MIN});
         it != s.end() && it->first <= q.y + d; it++)
      best = min(best, (q - Point<ll>(it->second,
                                      it->first)).dist2());
    s.insert({q.y, q.x});
  }
  return best;
}
// Half-plane intersection, O(n log n). Half-plane = LEFT
// of p -> p + d. Returns the CCW polygon ({} if empty or
// degenerate). Unbounded? add a big box (4 planes) first.
struct HP {
  PD p, d; ld ang;
  HP(PD a, PD b) : p(a), d(b - a), ang(atan2l(d.y, d.x)) {}
  bool out(PD r) const { return d.cross(r - p) < -1e-9; }
};
PD hpInter(const HP& s, const HP& t) {
  ld k = (t.p - s.p).cross(t.d) / s.d.cross(t.d);
  return s.p + s.d * k; }
vector<PD> halfPlanes(vector<HP> H) {
  sort(H.begin(), H.end(), [](const HP& a, const HP& b) {
    return a.ang < b.ang; });
  deque<HP> q;
  auto last = [&] {
    return hpInter(q.back(), q.end()[-2]); };
  for (auto& h : H) {
    while (q.size() > 1 && h.out(last()))
      q.pop_back();
    while (q.size() > 1 && h.out(hpInter(q[0], q[1])))
      q.pop_front();
    if (!q.empty() && fabsl(h.d.cross(q.back().d)) < 1e-9) {
      if (h.d.dot(q.back().d) < 0) return {};  // opposite
      if (h.out(q.back().p)) q.pop_back(); else continue;
    }
    q.push_back(h);
  }
  while (q.size() > 2 && q[0].out(last()))
    q.pop_back();
  while (q.size() > 2 && q.back().out(hpInter(q[0], q[1])))
    q.pop_front();
  if (q.size() < 3) return {};
  vector<PD> res;
  for (int i = 0; i < (int)q.size(); i++)
    res.push_back(hpInter(q[i], q[(i + 1) % q.size()]));
  return res;
}
/* NOTES: kernel of a polygon = halfPlanes of its edges.
   Hull area / perimeter: polygonArea2 / sum of dist().
   Width of a hull: min over edges of max lineDist. */
