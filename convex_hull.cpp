#include <bits/stdc++.h>
using namespace std;
#define forn(i, n) for (int i = 0; i < int(n); ++i)
#define sz(x) ((int) (x).size())

// primitives (primitives.cpp was missing from the repo; these are tested):
typedef long double ld; const ld eps = 1e-9;
bool gt(ld a, ld b) { return a > b + eps; }
bool ge(ld a, ld b) { return a > b - eps; }
struct pt {
    ld x, y;
    pt operator-(const pt& o) const { return {x - o.x, y - o.y}; }
    ld operator%(const pt& o) const { return x * o.y - y * o.x; }   // cross
    ld operator*(const pt& o) const { return x * o.x + y * o.y; }   // dot
    pt rot() const { return {-y, x}; }                              // +90 deg
    bool right() const { return x > eps || (fabsl(x) <= eps && y > eps); }  // angle in (-90, 90]
    bool operator<(const pt& o) const { return fabsl(x - o.x) > eps ? x < o.x : y < o.y - eps; }
    bool operator==(const pt& o) const { return fabsl(x - o.x) <= eps && fabsl(y - o.y) <= eps; }
};

bool cmpAngle(const pt &a, const pt &b) {
    bool ar = a.right(), br = b.right();
    if (ar ^ br)
        return ar;
    return gt(a % b, 0);
}

struct Hull {
    vector<pt> top, bot;

    void append(pt p) {
        while (bot.size() > 1 && ge((p - bot.back())
                % (bot.back() - *next(bot.rbegin())), 0))
            bot.pop_back();
        bot.push_back(p);
        while (top.size() > 1 && ge(0, (p - top.back())
                % (top.back() - *next(top.rbegin()))))
            top.pop_back();
        top.push_back(p);
    }

    void build(vector<pt> h) {
        sort(h.begin(), h.end());
        h.erase(unique(h.begin(), h.end()), h.end());
        top.clear(), bot.clear();
        for (pt p: h)
            append(p);
    }

    pt kth(int k) {
        if (k < sz(bot))
            return bot[k];
        else
            return top[sz(top) - (k - sz(bot)) - 2];
    }

    pt mostDistant(pt dir) {
        if (bot.empty()) {
            //empty hull
            return pt{1e18, 1e18};
        }
        if (bot.size() == 1)
            return bot.back();
        dir = dir.rot();
        int n = sz(top) + sz(bot) - 2;
        int L = -1, R = n;
        while (L + 1 < R) {
            int C = (L + R) / 2;
            pt v = kth((C + 1) % n) - kth(C);
            if (cmpAngle(dir, v)) //finds upper bound
                R = C;
            else
                L = C;
        }
        return kth(R % n);
    }
};
/* USAGE: Hull H; H.build(points);   (sorted + deduplicated inside)
   pt p = H.mostDistant(dir);  // hull point maximizing dot(p, dir), O(log n)
   e.g. max over points of a*x + b*y: dir = {a, b}.
   kth(k): k-th hull vertex going along bot then back along top. */
