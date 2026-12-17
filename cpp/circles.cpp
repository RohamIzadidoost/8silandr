// Circles. Needs geometry.cpp; PD = Point<ld>.
// Circle-line: points where line ab meets circle (c, r).
vector<PD> circleLine(PD c, ld r, PD a, PD b) {
  PD ab = b - a, p = project(a, b, c);
  ld s = a.cross(b, c), h2 = r * r - s * s / ab.dist2();
  if (h2 < -1e-12) return {};
  if (h2 < 1e-12) return {p};                    // tangent
  PD h = ab.unit() * sqrtl(h2);
  return {p - h, p + h};
}
// Circle-circle: false if no common point (or equal).
bool circleInter(PD a, ld r1, PD b, ld r2,
                 pair<PD, PD>* out) {
  if (a == b) return false;
  PD v = b - a;
  ld d2 = v.dist2(), sum = r1 + r2, dif = r1 - r2,
     p = (d2 + r1 * r1 - r2 * r2) / (d2 * 2),
     h2 = r1 * r1 - p * p * d2;
  if (sum * sum < d2 || dif * dif > d2) return false;
  PD mid = a + v * p,
     per = v.perp() * sqrtl(max((ld)0, h2) / d2);
  *out = {mid + per, mid - per};   // equal if tangent
  return true;
}
// Common tangents of (c1, r1), (c2, r2): pairs of touching
// points. External: r2 as is; internal: pass -r2.
// Tangents from a point p: tangents(c, r, p, 0).
vector<pair<PD, PD>> tangents(PD c1, ld r1, PD c2, ld r2) {
  PD d = c2 - c1;
  ld dr = r1 - r2, d2 = d.dist2(), h2 = d2 - dr * dr;
  if (d2 == 0 || h2 < 0) return {};
  vector<pair<PD, PD>> out;
  for (ld sg : {-1, 1}) {
    PD v = (d * dr + d.perp() * (sqrtl(h2) * sg)) / d2;
    out.push_back({c1 + v * r1, c2 + v * r2});
  }
  if (h2 == 0) out.pop_back();
  return out;
}
// Circumcircle of a triangle.
PD ccCenter(PD A, PD B, PD C) {
  PD b = C - A, c = B - A;
  return A + (b * c.dist2() - c * b.dist2()).perp()
             / b.cross(c) / 2;
}
// Minimum enclosing circle, expected O(n). {center, r}.
pair<PD, ld> mec(vector<PD> ps) {
  shuffle(ps.begin(), ps.end(), mt19937(time(0)));
  PD o = ps[0]; ld r = 0, e = 1 + 1e-10;
  for (int i = 0; i < (int)ps.size(); i++)
    if ((o - ps[i]).dist() > r * e) {
      o = ps[i], r = 0;
      for (int j = 0; j < i; j++)
        if ((o - ps[j]).dist() > r * e) {
          o = (ps[i] + ps[j]) / 2, r = (o - ps[i]).dist();
          for (int k = 0; k < j; k++)
            if ((o - ps[k]).dist() > r * e)
              o = ccCenter(ps[i], ps[j], ps[k]),
              r = (o - ps[i]).dist();
        }
    }
  return {o, r};
}
// Is d inside the circumcircle of a, b, c? Exact:
// 1 inside, 0 on it, -1 outside. |coord| <= 1e8 safe.
int inCircle(Point<ll> a, Point<ll> b, Point<ll> c,
             Point<ll> d) {
  if (a.cross(b, c) < 0) swap(b, c);           // make ccw
  __int128 ax = a.x - d.x, ay = a.y - d.y, bx = b.x - d.x,
    by = b.y - d.y, cx = c.x - d.x, cy = c.y - d.y;
  __int128 det = (ax * ax + ay * ay) * (bx * cy - by * cx)
               - (bx * bx + by * by) * (ax * cy - ay * cx)
               + (cx * cx + cy * cy) * (ax * by - ay * bx);
  return (det > 0) - (det < 0);
}
// Area of the intersection of two circles.
ld circleInterArea(PD a, ld r1, PD b, ld r2) {
  ld d = (a - b).dist();
  if (d >= r1 + r2) return 0;
  if (d <= fabsl(r1 - r2)) {
    ld r = min(r1, r2); return PI * r * r; }
  auto f = [&](ld r, ld R) {        // one circular segment
    ld al = acosl((d * d + r * r - R * R) / (2 * d * r));
    return r * r * (al - sinl(2 * al) / 2);
  };
  return f(r1, r2) + f(r2, r1);
}
// Area of (circle at c, radius r) AND polygon (any order).
ld circlePoly(PD c, ld r, vector<PD> ps) {
  auto arc = [&](PD p, PD q) {
    return atan2l(p.cross(q), p.dot(q)) * r * r; };
  auto tri = [&](PD p, PD q) {
    PD d = q - p;
    ld a = d.dot(p) / d.dist2(),
       b = (p.dist2() - r * r) / d.dist2(), det = a * a - b;
    if (det <= 0) return arc(p, q);
    ld s = max((ld)0, -a - sqrtl(det)),
       t = min((ld)1, -a + sqrtl(det));
    if (t < 0 || 1 <= s) return arc(p, q);
    PD u = p + d * s, v = p + d * t;
    return arc(p, u) + u.cross(v) + arc(v, q);
  };
  ld sum = 0;
  for (int i = 0, n = ps.size(); i < n; i++)
    sum += tri(ps[i] - c, ps[(i + 1) % n] - c);
  return fabsl(sum / 2);
}
/* NOTES: inversion in circle (c, r): p -> c + (p - c) *
   r^2 / |p - c|^2 (circles through c <-> lines).
   Point in circle: (p - c).dist2() <= r * r (exact, ll).
   Arc length r * theta; sector r^2 theta / 2; segment
   r^2 (theta - sin theta) / 2.  Circle through 3 lattice
   points: ccCenter with ld (center is rarely integer). */
