// Minimum_Enclosing_Circle(p, r) vs brute force: the smallest circle through 1, 2 or 3 of the
// points that contains all of them (long double, O(n^4)). Degenerate inputs on purpose:
// repeated points, all points on a line, lattice points (many cocircular), |coord| up to 1e9.
#include "prelude.h"
#include "geo_prelude.h"
#include "stress.h"
#include "8_Geometry/Heart.cpp"
#include "8_Geometry/Minimum_Enclosing_Circle.cpp"
typedef long double ld;
ld brute(const vector<pdd> &p) {
  int n = SZ(p);
  ld best = 1e300;
  auto check = [&](ld cx, ld cy, ld r) {
    if (r >= best) return;
    for (auto q : p) if (hypotl(q.X - cx, q.Y - cy) > r * (1 + 1e-12) + 1e-9) return;
    best = r;
  };
  if (n == 1) return 0;
  FOR (i, 0, n - 1) FOR (j, i + 1, n - 1) {
    ld cx = ((ld)p[i].X + p[j].X) / 2, cy = ((ld)p[i].Y + p[j].Y) / 2;
    check(cx, cy, hypotl(p[i].X - cx, p[i].Y - cy));
    FOR (k, j + 1, n - 1) {
      ld bx = p[j].X - p[i].X, by = p[j].Y - p[i].Y, qx = p[k].X - p[i].X, qy = p[k].Y - p[i].Y;
      ld d = 2 * (bx * qy - by * qx);
      if (d == 0) continue; // collinear: no circumcircle
      ld b2 = bx * bx + by * by, c2 = qx * qx + qy * qy;
      ld ux = (qy * b2 - by * c2) / d, uy = (bx * c2 - qx * b2) / d;
      check(p[i].X + ux, p[i].Y + uy, hypotl(ux, uy));
    }
  }
  return best;
}
int main() {
  int cases = 0; double worst = 0;
  FOR (it, 1, 20000) {
    int mode = it % 5, n = rnd(1, it % 7 ? 8 : 25);
    double R = mode == 4 ? 1e9 : mode == 3 ? 1e4 : 5;
    vector<pdd> p(n);
    for (auto &q : p) q = mode == 2 ? pdd(rndd(-R, R), rndd(-R, R)) : pdd(rnd(-R, R), rnd(-R, R));
    if (rnd(0, 4) == 0) { // all on one line
      double a = rnd(-3, 3), b = rnd(-3, 3);
      for (auto &q : p) q.Y = mode == 2 ? a * q.X + b : max(-R, min(R, a * q.X + b));
    }
    if (rnd(0, 4) == 0) FOR (i, 1, n - 1) if (rnd(0, 1)) p[i] = p[rnd(0, i - 1)]; // repeats
    if (rnd(0, 9) == 0) p.assign(n, p[0]); // one point
    double r;
    pdd c = Minimum_Enclosing_Circle(p, r);
    ld want = brute(p), scale = max((ld)1, (ld)R);
    bool ok = isfinite(r) && isfinite(c.X) && isfinite(c.Y) && fabsl(r - want) <= 2e-8 * scale;
    for (auto q : p) ok = ok && abs(q - c) <= r + 2e-8 * scale;
    if (!ok) {
      printf("mode %d: got r=%.12g c=(%.12g,%.12g) want r=%.12Lg\np:", mode, r, c.X, c.Y, want);
      for (auto q : p) printf(" (%.12g,%.12g)", q.X, q.Y);
      puts(""); fflush(stdout); assert(0);
    }
    worst = max(worst, (double)(fabsl(r - want) / scale));
    cases++;
  }
  printf("Minimum_Enclosing_Circle: %d cases OK (repeats, collinear, |coord| <= 1e9), max rel err %.2e\n", cases, worst);
}
