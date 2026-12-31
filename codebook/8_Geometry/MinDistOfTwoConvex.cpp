// distance between the convex hulls of A and B (0 if they
// meet); A, B non-empty, |coord| <= 5e8
double ConvexHullDist(vector<pll> A, vector<pll> B) {
  for (auto &p : B) p = pll(-p.X, -p.Y);
  vector<pll> C = Minkowski(A, B); // {a - b}
  if (PointInConvex(C, pll(0, 0))) return 0;
  double ans = 1e18;
  FOR (i, 0, SZ(C) - 1) {
    pll a = C[i], d = C[(i + 1) % SZ(C)] - a;
    double t = abs2(d) ? -dot(a, d) / (double)abs2(d) : 0;
    t = clamp(t, 0., 1.);
    ans = min(ans, hypot(a.X + d.X * t, a.Y + d.Y * t));
  }
  return ans;
}
