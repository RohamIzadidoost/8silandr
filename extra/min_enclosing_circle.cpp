#include <bits/stdc++.h>
using namespace std;

struct Pt { double x, y; };
vector<Pt> p;
Pt O;
double R2;

double d2(Pt a, Pt b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

Pt get_c(Pt a, Pt b, Pt c) {
    double a1 = b.x - a.x, b1 = b.y - a.y, c1 = (a1 * a1 + b1 * b1) / 2;
    double a2 = c.x - a.x, b2 = c.y - a.y, c2 = (a2 * a2 + b2 * b2) / 2;
    double d = a1 * b2 - a2 * b1;
    return {a.x + (c1 * b2 - c2 * b1) / d, a.y + (a1 * c2 - a2 * c1) / d};
}

void solve() {
    int n = p.size();
    mt19937 rng(time(0));
    shuffle(p.begin(), p.end(), rng);

    O = p[0];
    R2 = 0;

    for (int i = 1; i < n; i++) {
        if (d2(O, p[i]) > R2 + 1e-9) {
            O = p[i]; R2 = 0;
            for (int j = 0; j < i; j++) {
                if (d2(O, p[j]) > R2 + 1e-9) {
                    O = {(p[i].x + p[j].x) / 2.0, (p[i].y + p[j].y) / 2.0};
                    R2 = d2(O, p[i]);
                    for (int k = 0; k < j; k++) {
                        if (d2(O, p[k]) > R2 + 1e-9) {
                            O = get_c(p[i], p[j], p[k]);
                            R2 = d2(O, p[i]);
                        }
                    }
                }
            }
        }
    }
}