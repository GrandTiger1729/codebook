#include "prelude.h"
#include "geo_prelude.h"
#include "stress.h"
#include "8_Geometry/Intersection_of_polygon_and_circle.cpp"
// polyCircleInter(P, O, r): |P ∩ disk|, P simple, either orientation.
// Reference (independent of the template): integrate over x the length of
// {y : (x, y) in P and in the disk}, midpoint rule with about K strips in th below.
// Strips break at every vertex x (jumps at vertical edges) and where an edge
// crosses the circle (kinks).
const double PI_ = acos(-1);
double len(const vector<pdd> &P, pdd O, double r, double x) {
  double hh = r * r - (x - O.X) * (x - O.X), s = 0;
  if (hh <= 0) return 0;
  double y0 = O.Y - sqrt(hh), y1 = O.Y + sqrt(hh);
  vector<double> ys;
  FOR (i, 0, SZ(P) - 1) {
    pdd a = P[i], b = P[(i + 1) % SZ(P)];
    if ((a.X <= x) != (b.X <= x)) ys.pb(a.Y + (b.Y - a.Y) * (x - a.X) / (b.X - a.X));
  }
  sort(ALL(ys));
  for (int i = 0; i + 1 < SZ(ys); i += 2) s += max(0.0, min(ys[i + 1], y1) - max(ys[i], y0));
  return s;
}
double numeric(const vector<pdd> &P, pdd O, double r, int K) {
  // x = O.X - r cos(th), th in [0, pi]: smooth at the ends of the disk
  vector<double> br = {0, PI_};
  auto add = [&](double x) { if (fabs(x - O.X) < r) br.pb(acos((O.X - x) / r)); };
  FOR (i, 0, SZ(P) - 1) { // vertices, and where edges cross the circle
    pdd a = P[i] - O, d = P[(i + 1) % SZ(P)] - P[i];
    add(P[i].X);
    double A = dot(d, d), B = dot(a, d), D = B * B - A * (dot(a, a) - r * r);
    if (A > 0 && D > 0)
      for (double t : {(-B - sqrt(D)) / A, (-B + sqrt(D)) / A})
        if (0 < t && t < 1) add(P[i].X + d.X * t);
  }
  sort(ALL(br));
  double s = 0;
  FOR (j, 0, SZ(br) - 2) {
    double l = br[j], w = br[j + 1] - l;
    int m = max(1, int(K * w / PI_));
    FOR (k, 0, m - 1) {
      double th = l + (k + 0.5) * w / m;
      s += len(P, O, r, O.X - r * cos(th)) * r * sin(th) * w / m;
    }
  }
  return s;
}
// simple polygon, star-shaped around a random centre; dup keeps repeated vertices
vector<pdd> starPoly(vector<pdd> pts, bool dup) {
  sort(ALL(pts));
  if (!dup) pts.erase(unique(ALL(pts)), pts.end());
  pdd c(0, 0);
  for (pdd p : pts) c = c + p;
  c = c / SZ(pts) + pdd(rndd(-1e-3, 1e-3), rndd(-1e-3, 1e-3));
  stable_sort(ALL(pts), [&](pdd a, pdd b) { return atan2(a.Y - c.Y, a.X - c.X) < atan2(b.Y - c.Y, b.X - c.X); });
  return pts;
}
int main() {
  int cnt = 0; double worst = 0;
  FOR (it, 1, 6000) {
    // mode 0: lattice, integer r; 1: lattice, r^2 integer (vertices on the circle);
    // 2: real coords; 3: O on an edge's line; 4: O on a vertex, repeated vertices
    int mode = it % 5, L = mode == 2 ? 20 : 6;
    int n = rnd(3, 9);
    vector<pdd> pts(n);
    for (auto &p : pts) p = mode != 2 ? pdd(rnd(0, L), rnd(0, L)) : pdd(rndd(0, L), rndd(0, L));
    auto poly = starPoly(pts, mode == 4);
    if (SZ(poly) < 3) continue;
    if (rnd(0, 1)) reverse(ALL(poly));
    pdd O = mode != 2 ? pdd(rnd(0, L), rnd(0, L)) : pdd(rndd(0, L), rndd(0, L));
    double r = mode == 0 ? rnd(1, L) : mode == 1 ? sqrt(rnd(1, L * L)) : rndd(0.1, L);
    if (mode == 3) {
      int i = rnd(0, SZ(poly) - 1); pdd a = poly[i], b = poly[(i + 1) % SZ(poly)];
      O = rnd(0, 1) ? a - (b - a) * (double)rnd(1, 2) : a + (b - a) * 0.5;
    }
    if (mode == 4) O = poly[rnd(0, SZ(poly) - 1)];
    double got = polyCircleInter(poly, O, r), want = numeric(poly, O, r, 3000);
    cnt++;
    worst = max(worst, fabs(got - want));
    if (!(fabs(got - want) < 1e-4)) { // also catches NaN
      printf("mismatch got=%.10f want=%.10f r=%g O=(%g,%g) poly:", got, want, r, O.X, O.Y);
      for (pdd p : poly) printf(" (%g,%g)", p.X, p.Y);
      puts(""); fflush(stdout); assert(0);
    }
  }
  // big coordinates: error relative to r^2
  FOR (it, 1, 300) {
    int n = rnd(3, 9); vector<pdd> pts(n);
    for (auto &p : pts) p = pdd(rnd(-1e6, 1e6), rnd(-1e6, 1e6));
    auto poly = starPoly(pts, false); if (SZ(poly) < 3) continue;
    pdd O(rnd(-1e6, 1e6), rnd(-1e6, 1e6)); double r = rnd(1, 2e6);
    double got = polyCircleInter(poly, O, r), want = numeric(poly, O, r, 3000);
    cnt++;
    if (!(fabs(got - want) < 1e-5 * r * r)) {
      printf("big mismatch got=%.3f want=%.3f\n", got, want); fflush(stdout); assert(0);
    }
  }
  printf("polyCircleInter: %d cases OK vs numeric integration, max err %.2e\n", cnt, worst);
}
