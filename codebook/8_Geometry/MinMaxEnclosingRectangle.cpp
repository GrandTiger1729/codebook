const double INF = 1e18;
pdd solve(vector<pll> dots) {
#define diff(u, v) (dots[u] - dots[v])
#define vec(v) (dots[v] - dots[i])
  dots = hull(dots); // strict CCW
  int n = SZ(dots);
  if (n == 1) return pdd(0, 0);
  double Max = 0, Min = INF;
  dots.pb(dots[0]);
  for (int i = 0, u = 1, r = 1, l = 1; i < n; i++) {
    pll nw = vec(i + 1);
    while (cross(nw, vec(u + 1)) > cross(nw, vec(u)))
      u = (u + 1) % n;
    while (dot(nw, vec(r + 1)) > dot(nw, vec(r)))
      r = (r + 1) % n;
    if (!i) l = (r + 1) % n;
    while (dot(nw, vec(l + 1)) < dot(nw, vec(l)))
      l = (l + 1) % n;
    Min = min(Min, (double)(dot(nw, vec(r)) -
      dot(nw, vec(l))) * cross(nw, vec(u)) / abs2(nw));
    Max = max(Max, (abs(diff(r, l)) * abs(vec(u)) +
      cross(diff(r, l), vec(u))) / 2);
  }
  return pdd(Min, Max);
}
