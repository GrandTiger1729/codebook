// |simple polygon P cap circle(O, r)|, either orientation
double polyCircleInter(const vector<pdd> &P, pdd O,
  double r) {
  auto arg = [](pdd p, pdd q)
  { return atan2(cross(p, q), dot(p, q)); };
  auto tri = [&](pdd p, pdd q) { // signed, O at origin
    double r2 = r * r / 2; pdd d = q - p;
    double a = dot(d, p) / abs2(d);
    double det = a * a - (abs2(p) - r * r) / abs2(d);
    if (det <= 0) return arg(p, q) * r2;
    double s = max(0., -a - sqrt(det));
    double t = min(1., -a + sqrt(det));
    if (t < 0 || 1 <= s) return arg(p, q) * r2;
    pdd u = p + d * s, v = p + d * t;
    return arg(p, u) * r2 + cross(u, v) / 2 + arg(v, q) * r2;
  };
  double sum = 0;
  FOR (i, 0, SZ(P) - 1)
    sum += tri(P[i] - O, P[(i + 1) % SZ(P)] - O);
  return fabs(sum);
}
