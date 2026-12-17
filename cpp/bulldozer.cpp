#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Pt {
    ll x, y;
    int id;
};

struct Slope {
    int i, j;
    ll dx, dy;
    // Cross product to compare slopes without floating point
    bool operator<(const Slope& o) const {
        ll val = dy * o.dx - o.dy * dx;
        if (val != 0) return val < 0;
        return make_pair(i, j) < make_pair(o.i, o.j);
    }
};

// Returns 2 * Area
ll area2(Pt a, Pt b, Pt c) {
    return abs(a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y));
}

int main() {
    int n; cin >> n;
    vector<Pt> p(n);
    vector<int> pos(n); // pos[id] = current index in sorted array

    for (int i = 0; i < n; i++) {
        cin >> p[i].x >> p[i].y;
        p[i].id = i;
    }

    // 1. Initial Sort (Projection on a vertical-ish line)
    sort(p.begin(), p.end(), [](Pt a, Pt b) {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    });
    for (int i = 0; i < n; i++) pos[p[i].id] = i;

    // 2. Generate all pairs (slopes)
    vector<Slope> s;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            ll dx = p[j].x - p[i].x;
            ll dy = p[j].y - p[i].y;
            if (dx < 0 || (dx == 0 && dy < 0)) { dx = -dx; dy = -dy; }
            s.push_back({p[i].id, p[j].id, dx, dy});
        }
    }

    // 3. Sort slopes by angle
    sort(s.begin(), s.end());

    ll min_area2 = LLONG_MAX;

    // 4. Sweep through slopes
    for (int i = 0; i < s.size(); ) {
        int j = i;
        // Process all identical slopes as a block (collinear points)
        while (j < s.size() && !(s[i] < s[j]) && !(s[j] < s[i])) {
            int u = s[j].i, v = s[j].j;
            int l = pos[u], r = pos[v];
            if (l > r) swap(l, r);

            // The points forming the smallest triangle with (u, v) 
            // are at l-1 or r+1 in the current sorted p array
            if (l > 0) min_area2 = min(min_area2, area2(p[l], p[r], p[l-1]));
            if (r < n - 1) min_area2 = min(min_area2, area2(p[l], p[r], p[r+1]));
            j++;
        }

        // Swap the points to reflect the new order after the slope change
        for (int k = i; k < j; k++) {
            int u = s[k].i, v = s[k].j;
            int l = pos[u], r = pos[v];
            swap(p[l], p[r]);
            swap(pos[p[l].id], pos[p[r].id]);
        }
        i = j;
    }

    cout << fixed << setprecision(1) << min_area2 / 2.0 << endl;
    return 0;
}