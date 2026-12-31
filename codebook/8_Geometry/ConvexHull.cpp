vector<pll> hull(vector<pll> p) { // strict CCW, p[0] min
  sort(ALL(p)), p.erase(unique(ALL(p)), p.end());
  if (SZ(p) <= 1) return p;
  vector<pll> h(2 * SZ(p));
  int s = 0;
  FOR (k, 0, 1) {
    int t = s + 2;
    for (pll q : p) {
      while (s >= t && ori(h[s - 2], h[s - 1], q) <= 0) s--;
      h[s++] = q;
    }
    s--, reverse(ALL(p));
  }
  return {h.begin(), h.begin() + s};
}
