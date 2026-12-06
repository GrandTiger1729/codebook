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
pdd rot(pdd p, double c, double s) { return pdd(p.X * c - p.Y * s, p.X * s + p.Y * c); }
// Exact checks, no integration.
// tiling: a square around the disk cut into k x k jittered quads (some split into two triangles,
// some given a collinear, repeated or zero-area spike vertex); the pieces add up to pi r^2.
// onO puts a grid node exactly on O; snap moves nodes near the circle onto it; mid allows
// midpoints, only at small coordinates (a rounded midpoint far from 0 is off the edge).
double tiling(pdd O, double r, int k, bool onO, bool snap, bool mid, int &cells) {
  double R0 = r * rndd(1.01, 1.6), h = 2 * R0 / k;
  vector<vector<pdd>> g(k + 1, vector<pdd>(k + 1));
  FOR (i, 0, k) FOR (j, 0, k) { // moves < 0.43 h from the lattice, so every quad stays simple
    pdd p(O.X - R0 + i * h, O.Y - R0 + j * h);
    if (i != 0 && i != k) p.X += rndd(-0.2, 0.2) * h;
    if (j != 0 && j != k) p.Y += rndd(-0.2, 0.2) * h;
    double d = abs(p - O);
    if (snap && i != 0 && i != k && j != 0 && j != k && fabs(d - r) < 0.15 * h && rnd(0, 1))
      p = O + (p - O) * (r / d);
    g[i][j] = p;
  }
  if (onO && k % 2 == 0) g[k / 2][k / 2] = O;
  vector<vector<pdd>> pieces;
  FOR (i, 0, k - 1) FOR (j, 0, k - 1) {
    vector<pdd> q = {g[i][j], g[i + 1][j], g[i + 1][j + 1], g[i][j + 1]};
    int a = rnd(0, 1); // diagonal q[a] - q[a + 2]
    pdd x = q[a], y = q[a + 1], z = q[a + 2], w = q[(a + 3) % 4];
    if (rnd(0, 2) == 0 && cross(y - x, z - x) > 0 && cross(z - x, w - x) > 0)
      pieces.pb(vector<pdd>{x, y, z}), pieces.pb(vector<pdd>{x, z, w});
    else pieces.pb(q);
  }
  double sum = 0;
  for (auto &P : pieces) {
    int t = rnd(0, 5), e = rnd(0, SZ(P) - 1);
    pdd a = P[e], b = P[(e + 1) % SZ(P)];
    if (t == 0 && mid) P.insert(P.begin() + e + 1, (a + b) / 2); // collinear vertex
    if (t == 1) P.insert(P.begin() + e + 1, a); // repeated vertex
    if (t == 2) { // spike out and back: zero area
      pdd v(rndd(-h, h), rndd(-h, h));
      P.insert(P.begin() + e + 1, {a + v, a});
    }
    rotate(P.begin(), P.begin() + rnd(0, SZ(P) - 1), P.end());
    if (rnd(0, 1)) reverse(ALL(P));
    sum += polyCircleInter(P, O, r), cells++;
  }
  return sum;
}
// |disk(0, r) cap {y <= h}|; written without acos(h / r) and r * r - h * h, which lose
// all precision near h = r
double capArea(double r, double h) {
  long double R = r, H = max(-r, min(r, h)), d = R - H;
  long double th = 2 * asinl(sqrtl(d / (2 * R))); // = acos(h / r)
  return PI_ * r * r - (double)(R * R * th - H * sqrtl(d * (R + H)));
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
    // invariants: move everything, rotate about O, other start vertex and reversal, scale by 2^e
    double tol = 1e-9 * max(1.0, r * r);
    auto same = [&](const vector<pdd> &Q, pdd O2, double r2, double want2, const char *what) {
      double g2 = polyCircleInter(Q, O2, r2);
      if (!(fabs(g2 - want2) < tol * max(1.0, want2 / max(got, 1e-300))))
        printf("invariant (%s) got=%.15g want=%.15g\n", what, g2, want2), fflush(stdout), assert(0);
    };
    {
      pdd t(rndd(-100, 100), rndd(-100, 100)); vector<pdd> Q = poly;
      for (auto &p : Q) p = p + t;
      same(Q, O + t, r, got, "translate");
      double th = rndd(0, 2 * PI_), c = cos(th), sn = sin(th);
      Q = poly; for (auto &p : Q) p = O + rot(p - O, c, sn);
      same(Q, O, r, got, "rotate");
      Q = poly; rotate(Q.begin(), Q.begin() + rnd(0, SZ(Q) - 1), Q.end()); reverse(ALL(Q));
      same(Q, O, r, got, "start/reverse");
      double k = ldexp(1.0, rnd(-3, 3)); Q = poly;
      for (auto &p : Q) p = p * k;
      same(Q, O * k, r * k, got * k * k, "scale");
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
  // tiling must add up to pi r^2: ordinary, |coord| <= 1e9, tiny r next to 1e6
  int tilings = 0, cells = 0;
  FOR (it, 1, 3000) {
    int mode = it % 3; pdd O; double r;
    if (mode == 0) O = pdd(rndd(-10, 10), rndd(-10, 10)), r = rndd(0.5, 10);
    if (mode == 1) O = pdd(rnd(-1e9, 1e9), rnd(-1e9, 1e9)), r = rnd(1, 1e9);
    if (mode == 2) O = pdd(rndd(-1e6, 1e6), rndd(-1e6, 1e6)), r = rndd(1, 10) * 1e-6;
    int k = rnd(1, 8);
    double got = tiling(O, r, k, rnd(0, 1), rnd(0, 1), mode == 0, cells), want = PI_ * r * r;
    tilings++;
    if (!(fabs(got - want) < 1e-9 * r * r)) {
      printf("tiling mode=%d k=%d r=%.17g O=(%.17g,%.17g) got=%.17g want=%.17g\n",
             mode, k, r, O.X, O.Y, got, want);
      fflush(stdout); assert(0);
    }
  }
  // disk cut by one line at distance h, including near-tangent h = r (1 +- delta)
  int cuts = 0;
  FOR (it, 1, 20000) {
    double r = exp(rndd(log(1e-3), log(1e3))), h;
    double ds[] = {0, 1e-16, 1e-15, 1e-12, 1e-9, 1e-6, 1e-3};
    int c = rnd(0, 3); double dl = ds[rnd(0, 6)];
    h = c == 0 ? r * (1 - dl) : c == 1 ? r * (1 + dl) : c == 2 ? -r * (1 - dl) : rndd(-r, r);
    vector<pdd> T = {{10 * r, h}, {-10 * r, h}, {0, -10 * r}}; // other two edges >= 6.7 r from O
    double th = rndd(0, 2 * PI_), co = cos(th), sn = sin(th);
    pdd O(rndd(-1e3, 1e3), rndd(-1e3, 1e3));
    for (auto &p : T) p = O + rot(p, co, sn);
    if (rnd(0, 1)) reverse(ALL(T));
    double got = polyCircleInter(T, O, r), want = capArea(r, h);
    cuts++;
    if (!(fabs(got - want) < 1e-9 * r * r)) {
      printf("cut r=%.17g h=%.17g got=%.17g want=%.17g\n", r, h, got, want);
      fflush(stdout); assert(0);
    }
  }
  printf("polyCircleInter: %d cases OK vs numeric integration (each also translated, rotated, re-started, reversed, scaled), max err %.2e; %d tilings (%d pieces) sum to pi r^2; %d line cuts exact\n",
         cnt, worst, tilings, cells, cuts);
}
