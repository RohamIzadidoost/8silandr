// Floating-point geometry toolkit (long double holds ints up to ~1.8e19 exactly).
typedef long double ld; const ld EPS = 1e-9;
struct pt {
    ld x, y;
    pt operator+(pt o) const { return {x + o.x, y + o.y}; }
    pt operator-(pt o) const { return {x - o.x, y - o.y}; }
    pt operator*(ld k) const { return {x * k, y * k}; }
    pt operator/(ld k) const { return {x / k, y / k}; }
};
ld dot(pt a, pt b) { return a.x * b.x + a.y * b.y; }
ld cross(pt a, pt b) { return a.x * b.y - a.y * b.x; }
ld norm(pt a) { return dot(a, a); }
ld len(pt a) { return sqrtl(norm(a)); }
// distance from p to segment [a, b]
ld seg_dist(pt a, pt b, pt p) {
    if (norm(b - a) < EPS) return len(p - a);
    ld t = max((ld)0, min((ld)1, dot(p - a, b - a) / norm(b - a)));
    return len(p - (a + (b - a) * t));
}
// intersection of LINES a-b and c-d (not parallel: cross(b-a, d-c) != 0)
pt line_inter(pt a, pt b, pt c, pt d) { return a + (b - a) * (cross(c - a, d - c) / cross(b - a, d - c)); }
// part of polygon P on the LEFT of directed line a -> b (convex cut)
vector<pt> poly_cut(const vector<pt>& P, pt a, pt b) {
    vector<pt> res; int n = P.size();
    for (int i = 0; i < n; i++) {
        pt c = P[i], d = P[(i + 1) % n];
        ld s1 = cross(b - a, c - a), s2 = cross(b - a, d - a);
        if (s1 >= -EPS) res.push_back(c);
        if ((s1 > EPS && s2 < -EPS) || (s1 < -EPS && s2 > EPS)) res.push_back(line_inter(a, b, c, d));
    }
    return res;
}
ld area(const vector<pt>& P) {            // signed, ccw > 0
    ld s = 0;
    for (int i = 0, n = P.size(); i < n; i++) s += cross(P[i], P[(i + 1) % n]);
    return s / 2;
}
// Minimum enclosing circle, randomized, expected O(n). Returns {center, r}.
pair<pt, ld> circum(pt a, pt b, pt c) {
    pt B = b - a, C = c - a; ld d = 2 * cross(B, C);
    pt o = pt{C.y * norm(B) - B.y * norm(C), B.x * norm(C) - C.x * norm(B)} / d;
    return {a + o, len(o)};
}
pair<pt, ld> mec(vector<pt> P) {
    shuffle(P.begin(), P.end(), mt19937(7));
    pt o = P[0]; ld r = 0, e = 1 + 1e-12;
    for (int i = 0; i < (int)P.size(); i++) if (len(o - P[i]) > r * e) {
        o = P[i], r = 0;
        for (int j = 0; j < i; j++) if (len(o - P[j]) > r * e) {
            o = (P[i] + P[j]) / 2, r = len(o - P[i]);
            for (int k = 0; k < j; k++) if (len(o - P[k]) > r * e) tie(o, r) = circum(P[i], P[j], P[k]);
        }
    }
    return {o, r};
}
// Closest pair: min SQUARED distance, O(n log n).
ld closest_pair(vector<pt> p) {
    sort(p.begin(), p.end(), [](pt a, pt b) { return a.x < b.x; });
    set<pair<ld, ld>> s; ld best = 1e30; int j = 0;
    for (int i = 0; i < (int)p.size(); i++) {
        ld d = sqrtl(best);
        while (p[i].x - p[j].x > d) s.erase({p[j].y, p[j].x}), j++;
        for (auto it = s.lower_bound({p[i].y - d, -1e30}); it != s.end() && it->first <= p[i].y + d; it++)
            best = min(best, norm(p[i] - pt{it->second, it->first}));
        s.insert({p[i].y, p[i].x});
    }
    return best;
}
// Diameter (max SQUARED distance) of a convex polygon h in order, no collinear
// points (rotating calipers, O(n)). Use on the convex hull.
ld diameter2(const vector<pt>& h) {
    int n = h.size(); ld best = 0;
    if (n < 3) return n == 2 ? norm(h[0] - h[1]) : 0;
    for (int i = 0, j = 1; i < n; i++) {
        int ni = (i + 1) % n;
        while (fabsl(cross(h[ni] - h[i], h[(j + 1) % n] - h[i])) > fabsl(cross(h[ni] - h[i], h[j] - h[i]))) j = (j + 1) % n;
        best = max({best, norm(h[i] - h[j]), norm(h[ni] - h[j])});
    }
    return best;
}
// Half-plane intersection, O(n log n). Half-plane = LEFT side of p -> p + d.
// Returns the ccw polygon (empty if empty / degenerate). For possibly
// unbounded answers add a big bounding box (4 half-planes) first.
struct HP {
    pt p, d; ld ang;
    HP(pt a, pt b) : p(a), d(b - a), ang(atan2l(d.y, d.x)) {}
    bool out(pt r) const { return cross(d, r - p) < -EPS; }
};
pt hp_inter(const HP& s, const HP& t) { return s.p + s.d * (cross(t.p - s.p, t.d) / cross(s.d, t.d)); }
vector<pt> hp_intersection(vector<HP> H) {
    sort(H.begin(), H.end(), [](const HP& a, const HP& b) { return a.ang < b.ang; });
    deque<HP> dq;
    for (auto& h : H) {
        while (dq.size() > 1 && h.out(hp_inter(dq.back(), dq[dq.size() - 2]))) dq.pop_back();
        while (dq.size() > 1 && h.out(hp_inter(dq[0], dq[1]))) dq.pop_front();
        if (!dq.empty() && fabsl(cross(h.d, dq.back().d)) < EPS) {
            if (dot(h.d, dq.back().d) < 0) return {};      // opposite, parallel
            if (h.out(dq.back().p)) dq.pop_back(); else continue;
        }
        dq.push_back(h);
    }
    while (dq.size() > 2 && dq[0].out(hp_inter(dq.back(), dq[dq.size() - 2]))) dq.pop_back();
    while (dq.size() > 2 && dq.back().out(hp_inter(dq[0], dq[1]))) dq.pop_front();
    if (dq.size() < 3) return {};
    vector<pt> res;
    for (int i = 0; i < (int)dq.size(); i++) res.push_back(hp_inter(dq[i], dq[(i + 1) % dq.size()]));
    return res;
}
/* NOTES: convex polygon & line: poly_cut twice. Kernel of a polygon = HP of
   its edges (ccw order). Point-line distance: |cross(b-a, p-a)| / len(b-a).
   Angle of vector: atan2l(y, x) in (-pi, pi]. */
