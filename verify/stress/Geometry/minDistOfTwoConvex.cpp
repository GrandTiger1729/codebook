// ConvexHullDist(A, B): distance between the convex hulls of A and B, 0 if they meet.
// Reference: exact __int128 intersection test (crossing segments, or a vertex inside the other
// hull), else min point-segment distance over both directions in long double. Independent of
// Minkowski / PointInConvex. Covers degenerate hulls (one point, segments) and |coord| <= 5e8.
#include "prelude.h"
#include "8_Geometry/Default_code_int.cpp"
#include "stress.h"
#include "8_Geometry/Convex_hull.cpp"
#include "8_Geometry/Minkowski_Sum.cpp"
#include "8_Geometry/PointInConvex.cpp"
#include "8_Geometry/minDistOfTwoConvex.cpp"

typedef __int128 L;
typedef long double ld;
int sg(L x) { return (x > 0) - (x < 0); }
int ori128(pll a, pll b, pll c) { return sg((L)(b.X - a.X) * (c.Y - a.Y) - (L)(b.Y - a.Y) * (c.X - a.X)); }
bool onSeg(pll a, pll b, pll p) {
  return ori128(a, b, p) == 0 && min(a.X, b.X) <= p.X && p.X <= max(a.X, b.X) &&
         min(a.Y, b.Y) <= p.Y && p.Y <= max(a.Y, b.Y);
}
bool segInter(pll a, pll b, pll c, pll d) {
  int o1 = ori128(a, b, c), o2 = ori128(a, b, d), o3 = ori128(c, d, a), o4 = ori128(c, d, b);
  if (o1 * o2 < 0 && o3 * o4 < 0) return true;
  return onSeg(a, b, c) || onSeg(a, b, d) || onSeg(c, d, a) || onSeg(c, d, b);
}
bool inside(const vector<pll> &H, pll p) { // H strict CCW with >= 3 vertices; boundary counts
  FOR (i, 0, SZ(H) - 1) if (ori128(H[i], H[(i + 1) % SZ(H)], p) < 0) return false;
  return true;
}
ld psd(pll a, pll b, pll p) { // point-segment distance
  ld dx = b.X - a.X, dy = b.Y - a.Y, l = dx * dx + dy * dy, t = 0;
  if (l > 0) t = max((ld)0, min((ld)1, ((p.X - a.X) * dx + (p.Y - a.Y) * dy) / l));
  ld x = a.X + dx * t - p.X, y = a.Y + dy * t - p.Y;
  return sqrtl(x * x + y * y);
}
ld brute(const vector<pll> &A, const vector<pll> &B) {
  auto hA = hull(A), hB = hull(B); // trusted: tested separately against an __int128 hull
  int n = SZ(hA), m = SZ(hB);
  FOR (i, 0, n - 1) FOR (j, 0, m - 1)
    if (segInter(hA[i], hA[(i + 1) % n], hB[j], hB[(j + 1) % m])) return 0;
  if (n >= 3 && inside(hA, hB[0])) return 0;
  if (m >= 3 && inside(hB, hA[0])) return 0;
  ld r = 1e30;
  FOR (i, 0, n - 1) FOR (j, 0, m - 1)
    r = min({r, psd(hA[i], hA[(i + 1) % n], hB[j]), psd(hB[j], hB[(j + 1) % m], hA[i])});
  return r;
}
int main() {
  int cases = 0, zero = 0, deg = 0;
  FOR (it, 1, 40000) {
    ll R = it % 10 == 0 ? 500000000 : it % 3 ? 6 : 1000;
    auto gen = [&]() {
      int n = rnd(1, it % 4 ? 7 : 30);
      ll cx = rnd(-R, R) / 2, cy = rnd(-R, R) / 2, s = max(1LL, R / 2);
      vector<pll> P(n);
      for (auto &p : P) p = pll(clamp(cx + rnd(-s, s), -R, R), clamp(cy + rnd(-s, s), -R, R));
      if (rnd(0, 9) == 0) { ll a = rnd(-2, 2); for (auto &p : P) p.Y = clamp(cy + a * (p.X - cx), -R, R); }
      if (rnd(0, 14) == 0) P.assign(n, P[0]);
      return P;
    };
    auto A = gen(), B = gen();
    deg += SZ(hull(A)) < 3 || SZ(hull(B)) < 3;
    ld want = brute(A, B);
    double got = ConvexHullDist(A, B);
    zero += want == 0;
    ld tol = 1e-9 * max((ld)1, (ld)R);
    if (!(fabsl(got - want) <= tol)) {
      printf("got %.12f want %.12Lf\nA:", got, want);
      for (auto [x, y] : A) printf(" (%lld,%lld)", x, y);
      printf("\nB:");
      for (auto [x, y] : B) printf(" (%lld,%lld)", x, y);
      puts(""); fflush(stdout); assert(0);
    }
    cases++;
  }
  printf("ConvexHullDist: %d cases OK (%d touching/overlapping, %d with a point or segment hull)\n", cases, zero, deg);
}
