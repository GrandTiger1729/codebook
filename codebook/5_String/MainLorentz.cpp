vector<pair<int, int>> rep[N]; // group by length
// [lo, hi] in rep[l]: s[p, p + l) = s[p + l, p + 2l) for
// p in [lo, hi], each square once; '%' not in s
void main_lorentz(const string &s, int L, int R) {
  int n = R - L, M = (L + R) / 2;
  if (n < 2) return;
  main_lorentz(s, L, M), main_lorentz(s, M, R);
  string u = s.substr(L, M - L), v = s.substr(M, R - M),
    ru(u.rbegin(), u.rend()), rv(v.rbegin(), v.rend());
  auto A = Zalgo(v + '%' + u), B = Zalgo(ru + '%' + rv);
  // s[i] = s[i + l] for all i in [c - x, c + y); add
  // the squares s[p, p + 2l) with M - 2l < p < c <= p + l
  auto add = [&](int l, int c, int x, int y) {
    int lo = max({c - x, c - l, M - 2 * l + 1});
    int hi = min(c + y - l, c - 1);
    if (lo <= hi) rep[l].pb(lo, hi);
  };
  FOR (l, 1, n / 2) {
    int k = n + 1 - l;
    add(l, M - l, B[l], A[k]); // centre p + l < M
    add(l, M, B[k], A[l]); // centre p + l >= M
  }
}
