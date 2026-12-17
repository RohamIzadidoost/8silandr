#include <bits/stdc++.h>
using namespace std;

typedef long double ld;
const ld EPS = 1e-9;

struct Pt { ld x, y; int id; };
struct Edge { int u, v; bool operator==(const Edge& o) const { return (u==o.u && v==o.v) || (u==o.v && v==o.u); }};
struct Tri { int p[3]; Pt c; ld r2; bool active; };

ld d2(Pt a, Pt b) { return (a.x - b.x)*(a.x - b.x) + (a.y - b.y)*(a.y - b.y); }

// Calculate circumcenter and radius squared
void get_c(Tri& t, Pt a, Pt b, Pt c) {
    ld d = 2 * (a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y));
    t.c.x = ((a.x*a.x + a.y*a.y)*(b.y - c.y) + (b.x*b.x + b.y*b.y)*(c.y - a.y) + (c.x*c.x + c.y*c.y)*(a.y - b.y)) / d;
    t.c.y = ((a.x*a.x + a.y*a.y)*(c.x - b.x) + (b.x*b.x + b.y*b.y)*(a.x - c.x) + (c.x*c.x + c.y*c.y)*(b.x - a.x)) / d;
    t.r2 = d2(t.c, a);
}

bool in_circ(Tri t, Pt p) { return d2(t.c, p) < t.r2 - EPS; }

vector<Tri> triangulate(vector<Pt>& points) {
    int n = points.size();
    ld mx = -1e18, my = -1e18, mix = 1e18, miy = 1e18;
    for(auto& p : points) mx = max(mx, p.x), my = max(my, p.y), mix = min(mix, p.x), miy = min(miy, p.y);
    ld dx = mx - mix, dy = my - miy, dmax = max(dx, dy), midx = (mix + mx) / 2, midy = (miy + my) / 2;
    
    // Super-triangle
    Pt p1 = {midx - 20 * dmax, midy - dmax, n}, p2 = {midx, midy + 20 * dmax, n + 1}, p3 = {midx + 20 * dmax, midy - dmax, n + 2};
    points.push_back(p1); points.push_back(p2); points.push_back(p3);

    vector<Tri> tris;
    Tri st = {{n, n + 1, n + 2}, {}, 0, true}; get_c(st, p1, p2, p3);
    tris.push_back(st);

    for (int i = 0; i < n; i++) {
        vector<Edge> polygon;
        for (auto& t : tris) {
            if (t.active && in_circ(t, points[i])) {
                t.active = false;
                polygon.push_back({t.p[0], t.p[1]});
                polygon.push_back({t.p[1], t.p[2]});
                polygon.push_back({t.p[2], t.p[0]});
            }
        }
        vector<Edge> boundary;
        for(int j=0; j<polygon.size(); j++) {
            bool shared = false;
            for(int k=0; k<polygon.size(); k++) if(j!=k && polygon[j] == polygon[k]) { shared = true; break; }
            if(!shared) boundary.push_back(polygon[j]);
        }
        for (auto& e : boundary) {
            Tri nt = {{e.u, e.v, i}, {}, 0, true};
            get_c(nt, points[e.u], points[e.v], points[i]);
            tris.push_back(nt);
        }
    }
    vector<Tri> res;
    for(auto& t : tris) if(t.active && t.p[0]<n && t.p[1]<n && t.p[2]<n) res.push_back(t);
    return res;
}




#########################


#include <bits/stdc++.h>
using namespace std;

typedef long double ld;
const ld EPS = 1e-9;

struct Pt { ld x, y; int id; };
struct Edge { int u, v; bool operator==(const Edge& o) const { return (u==o.u && v==o.v) || (u==o.v && v==o.u); }};
struct Tri { int p[3]; Pt c; ld r2; bool active; };

ld d2(Pt a, Pt b) { return (a.x - b.x)*(a.x - b.x) + (a.y - b.y)*(a.y - b.y); }

// Calculate circumcenter and radius squared
void get_c(Tri& t, Pt a, Pt b, Pt c) {
    ld d = 2 * (a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y));
    t.c.x = ((a.x*a.x + a.y*a.y)*(b.y - c.y) + (b.x*b.x + b.y*b.y)*(c.y - a.y) + (c.x*c.x + c.y*c.y)*(a.y - b.y)) / d;
    t.c.y = ((a.x*a.x + a.y*a.y)*(c.x - b.x) + (b.x*b.x + b.y*b.y)*(a.x - c.x) + (c.x*c.x + c.y*c.y)*(b.x - a.x)) / d;
    t.r2 = d2(t.c, a);
}

bool in_circ(Tri t, Pt p) { return d2(t.c, p) < t.r2 - EPS; }

vector<Tri> triangulate(vector<Pt>& points) {
    int n = points.size();
    ld mx = -1e18, my = -1e18, mix = 1e18, miy = 1e18;
    for(auto& p : points) mx = max(mx, p.x), my = max(my, p.y), mix = min(mix, p.x), miy = min(miy, p.y);
    ld dx = mx - mix, dy = my - miy, dmax = max(dx, dy), midx = (mix + mx) / 2, midy = (miy + my) / 2;
    
    // Super-triangle
    Pt p1 = {midx - 20 * dmax, midy - dmax, n}, p2 = {midx, midy + 20 * dmax, n + 1}, p3 = {midx + 20 * dmax, midy - dmax, n + 2};
    points.push_back(p1); points.push_back(p2); points.push_back(p3);

    vector<Tri> tris;
    Tri st = {{n, n + 1, n + 2}, {}, 0, true}; get_c(st, p1, p2, p3);
    tris.push_back(st);

    for (int i = 0; i < n; i++) {
        vector<Edge> polygon;
        for (auto& t : tris) {
            if (t.active && in_circ(t, points[i])) {
                t.active = false;
                polygon.push_back({t.p[0], t.p[1]});
                polygon.push_back({t.p[1], t.p[2]});
                polygon.push_back({t.p[2], t.p[0]});
            }
        }
        vector<Edge> boundary;
        for(int j=0; j<polygon.size(); j++) {
            bool shared = false;
            for(int k=0; k<polygon.size(); k++) if(j!=k && polygon[j] == polygon[k]) { shared = true; break; }
            if(!shared) boundary.push_back(polygon[j]);
        }
        for (auto& e : boundary) {
            Tri nt = {{e.u, e.v, i}, {}, 0, true};
            get_c(nt, points[e.u], points[e.v], points[i]);
            tris.push_back(nt);
        }
    }
    vector<Tri> res;
    for(auto& t : tris) if(t.active && t.p[0]<n && t.p[1]<n && t.p[2]<n) res.push_back(t);
    return res;
}