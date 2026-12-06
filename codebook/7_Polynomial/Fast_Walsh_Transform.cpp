// keep one of OR/AND/XOR; needs MOD, add, sub, mul
void fwt(vector<int> &a, bool inv) { // 0 <= a[i] < MOD
  for (int L = 1, n = a.size(); L < n; L <<= 1)
    for (int i = 0; i < n; i += L * 2)
      FOR (j, i, i + L - 1) {
        int &x = a[j], &y = a[j + L];
        y = inv ? sub(y, x) : add(y, x); // OR
        x = inv ? sub(x, y) : add(x, y); // AND
        tie(x, y) = pair(add(x, y), sub(x, y)); // XOR
      }
} // XOR inv: then multiply every a[i] by 1/n
vector<int> subset_convolution(const vector<int> &a,
  const vector<int> &b) { // OR fwt; |a| = |b| = 2^L
  int n = a.size(), L = __lg(n);
  vector f(L + 1, vector<int>(n)), g = f, h = f;
  FOR (i, 0, n - 1) {
    int k = __builtin_popcount(i);
    f[k][i] = a[i], g[k][i] = b[i];
  }
  FOR (i, 0, L) fwt(f[i], 0), fwt(g[i], 0); // OR fwt
  FOR (i, 0, L) FOR (j, 0, i) FOR (x, 0, n - 1)
    h[i][x] = add(h[i][x], mul(f[j][x], g[i - j][x]));
  FOR (i, 0, L) fwt(h[i], 1); // OR fwt
  vector<int> c(n);
  FOR (i, 0, n - 1) c[i] = h[__builtin_popcount(i)][i];
  return c; // c[S] = sum_{T subset S} a[T] * b[S \ T]
}
