// ONE point type for all geometry (KACTL style).
// Point<ll>: exact (+ - * dot cross). Point<ld>: anything
// with division / sqrt / angles.
typedef long double ld;
const ld PI = acosl(-1);
template<class T> int sgn(T x) { return (x > 0) - (x < 0); }
template<class T> struct Point {
  typedef Point P; T x, y;
  explicit Point(T x = 0, T y = 0) : x(x), y(y) {}
  bool operator<(P p) const {
    return tie(x, y) < tie(p.x, p.y); }
  bool operator==(P p) const {
    return tie(x, y) == tie(p.x, p.y); }
  P operator+(P p) const { return P(x + p.x, y + p.y); }
  P operator-(P p) const { return P(x - p.x, y - p.y); }
  P operator*(T d) const { return P(x * d, y * d); }
  P operator/(T d) const { return P(x / d, y / d); }
  T dot(P p) const { return x * p.x + y * p.y; }
  T cross(P p) const { return x * p.y - y * p.x; }
  T cross(P a, P b) const {
    return (a - *this).cross(b - *this); }
  T dist2() const { return x * x + y * y; }
  ld dist() const { return sqrtl((ld)dist2()); }
  ld angle() const { return atan2l(y, x); }   // [-pi, pi]
  P unit() const { return *this / dist(); }
  P perp() const { return P(-y, x); }         // +90 deg ccw
  P normal() const { return perp().unit(); }
  P rotate(ld a) const {                  // ccw, radians
    ld c = cosl(a), s = sinl(a);
    return P(x * c - y * s, x * s + y * c); }
};
// cross(a, b) > 0: b is ccw (left) of a.
// p.cross(a, b) > 0: a -> b turns left seen from p.
// sideOf: 1 left, 0 on, -1 right.
template<class P> int sideOf(P s, P e, P p) {
  return sgn(s.cross(e, p)); }

// ---------------- lines and segments ----------------
template<class P> bool onSegment(P s, P e, P p) {
  return p.cross(s, e) == 0 && (s - p).dot(e - p) <= 0; }
// Segment intersection: {} none, {p} one point, {a, b} the
// common segment. Exact with ll only if the answer is a
// lattice point: else use Point<ld> (or ll + rational).
template<class P> vector<P> segInter(P a, P b, P c, P d) {
  auto oa = c.cross(d, a), ob = c.cross(d, b),
       oc = a.cross(b, c), od = a.cross(b, d);
  if (sgn(oa) * sgn(ob) < 0 && sgn(oc) * sgn(od) < 0)
    return {(a * ob - b * oa) / (ob - oa)};
  set<P> s;
  if (onSegment(c, d, a)) s.insert(a);
  if (onSegment(c, d, b)) s.insert(b);
  if (onSegment(a, b, c)) s.insert(c);
  if (onSegment(a, b, d)) s.insert(d);
  return {s.begin(), s.end()};
}
// Do segments touch? (exact for ll, no division)
template<class P> bool segTouch(P a, P b, P c, P d) {
  int s1 = sideOf(a, b, c), s2 = sideOf(a, b, d),
      s3 = sideOf(c, d, a), s4 = sideOf(c, d, b);
  if (s1 * s2 < 0 && s3 * s4 < 0) return true;
  return onSegment(a, b, c) || onSegment(a, b, d) ||
         onSegment(c, d, a) || onSegment(c, d, b);
}
// Lines s1e1, s2e2: {1, p} one point, {0, _} parallel,
// {-1, _} same line. Use Point<ld>.
template<class P> pair<int, P> lineInter(P s1, P e1,
                                         P s2, P e2) {
  auto d = (e1 - s1).cross(e2 - s2);
  if (d == 0) return {-(s1.cross(e1, s2) == 0), P(0, 0)};
  auto p = s2.cross(e1, e2), q = s2.cross(e2, s1);
  return {1, (s1 * p + e1 * q) / d};
}
typedef Point<ld> PD;
ld lineDist(PD a, PD b, PD p) {     // signed, > 0 = left
  return (b - a).cross(p - a) / (b - a).dist(); }
ld segDist(PD s, PD e, PD p) {
  if (s == e) return (p - s).dist();
  ld d = (e - s).dist2(),
     t = min(d, max((ld)0, (p - s).dot(e - s)));
  return ((p - s) * d - (e - s) * t).dist() / d;
}
PD project(PD a, PD b, PD p) {      // foot on line ab
  PD d = b - a;
  return a + d * ((p - a).dot(d) / d.dist2()); }
PD reflect(PD a, PD b, PD p) {
  return project(a, b, p) * 2 - p; }

// ---------------- polygons ----------------
template<class T>
T polygonArea2(const vector<Point<T>>& v) {
  T a = v.back().cross(v[0]);         // signed, ccw > 0
  for (int i = 0; i + 1 < (int)v.size(); i++)
    a += v[i].cross(v[i + 1]);
  return a;
}
// 1 inside, 0 outside, -1 on the boundary. O(n), exact.
template<class P> int inPolygon(const vector<P>& p, P a) {
  int cnt = 0, n = p.size();
  for (int i = 0; i < n; i++) {
    P q = p[(i + 1) % n];
    if (onSegment(p[i], q, a)) return -1;
    cnt ^= ((a.y < p[i].y) - (a.y < q.y)) *
           sgn(a.cross(p[i], q)) > 0;
  }
  return cnt;
}
// Pick: A = I + B/2 - 1. Returns {interior, boundary}.
pair<ll, ll> latticePoints(const vector<Point<ll>>& v) {
  ll B = 0, A2 = llabs(polygonArea2(v));
  for (int i = 0, n = v.size(); i < n; i++) {
    auto d = v[(i + 1) % n] - v[i];
    B += __gcd(llabs(d.x), llabs(d.y));
  }
  return {(A2 - B + 2) / 2, B};
}
PD centroid(const vector<PD>& v) {  // of the polygon area
  PD res(0, 0); ld A = 0;
  for (int i = 0, n = v.size(); i < n; i++) {
    PD a = v[i], b = v[(i + 1) % n];
    res = res + (a + b) * a.cross(b); A += a.cross(b);
  }
  return res / A / 3;
}
// Part of polygon to the LEFT of s -> e (cut a convex
// polygon by a line; for the right side swap s and e).
vector<PD> polygonCut(const vector<PD>& poly, PD s, PD e) {
  vector<PD> res; int n = poly.size();
  for (int i = 0; i < n; i++) {
    PD cur = poly[i], prv = poly[(i + n - 1) % n];
    ld a = s.cross(e, cur), b = s.cross(e, prv);
    if (a * b < 0)                  // edge crosses the line
      res.push_back(cur + (prv - cur) * (a / (a - b)));
    if (a >= 0) res.push_back(cur);
  }
  return res;
}
// ---------------- angular sort (exact) ----------------
// Order by angle in [0, 2pi) from the +x axis.
template<class P> bool upper(P p) {
  return p.y < 0 || (p.y == 0 && p.x < 0); }
template<class P> bool angleLess(P a, P b) {
  if (upper(a) != upper(b)) return upper(a) < upper(b);
  return a.cross(b) > 0;       // ties: same direction
}
/* NOTES
 - Planar graph faces: sort each vertex's neighbours by
   angle; from edge u->v the next edge of the face is the
   neighbour of v right after u (cyclically, clockwise).
 - Point in triangle: inPolygon({a, b, c}, p).
 - Line as ax + by + c = 0 through p, q:
   a = q.y - p.y, b = p.x - q.x, c = -(a p.x + b p.y).
 - Perpendicular bisector of ab: through (a + b) / 2, dir
   (b - a).perp(). Angle bisector at b: dir
   (a - b).unit() + (c - b).unit().
 - Rotate p around o by t: o + (p - o).rotate(t).
 - Heron: S = sqrt(s(s-a)(s-b)(s-c)), s = (a+b+c)/2.
   Equilateral: a^2 sqrt(3)/4. Pyramid / cone: base*h/3.
   Sphere: V = 4/3 pi r^3, S = 4 pi r^2. Cap of height h:
   V = pi h^2 (3r - h)/3. Polygon in degrees: (n-2)*180.
 - |coords| <= 1e9 with ll: cross fits (4e18 < 9.2e18),
   sums of crosses (area) may not: use __int128 / ld. */
