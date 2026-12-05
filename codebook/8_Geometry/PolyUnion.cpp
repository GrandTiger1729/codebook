// area of union; polygons ccw, simple (not nec. convex)
double polyUnion(vector<vector<pll>> &poly) {
  double res = 0;
  for (auto &p : poly) FOR (a, 0, SZ(p) - 1) {
    pll A = p[a], B = p[(a + 1) % SZ(p)];
    auto t = [&](pll P) // P = A + t (B - A)
    { return 1. * dot(P - A, B - A) / abs2(B - A); };
    vector<pair<double, int>> segs = {{0, 0}, {1, 0}};
    for (auto &q : poly) if (&q != &p)
      FOR (b, 0, SZ(q) - 1) {
        pll C = q[b], D = q[(b + 1) % SZ(q)];
        int sc = ori(A, B, C), sd = ori(A, B, D);
        if (sc != sd && min(sc, sd) < 0) {
          double sa = cross(D - C, A - C),
            sb = cross(D - C, B - C);
          segs.pb(sa / (sa - sb), sign(sc - sd));
        }
        if (!sc && !sd && &q < &p &&
          sign(dot(B - A, D - C)) > 0)
          segs.pb(t(C), 1), segs.pb(t(D), -1);
      }
    sort(ALL(segs));
    for (auto &s : segs) s.X = clamp(s.X, 0., 1.);
    double sum = 0; int cnt = 0;
    FOR (j, 1, SZ(segs) - 1) if (!(cnt += segs[j - 1].Y))
      sum += segs[j].X - segs[j - 1].X;
    res += cross(A, B) * sum;
  }
  return res / 2;
}
