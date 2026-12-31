vector<pll> Minkowski(vector<pll> A, vector<pll> B) {
  // strict CCW hull, p[0] lexical min
  A = hull(A), B = hull(B); // A, B non-empty, |coord| <= 1e9
  int n = SZ(A), m = SZ(B);
  vector<pll> C; // CCW, no 3 collinear
  for (int i = 0, j = 0; i < n || j < m;) {
    C.pb(A[i % n] + B[j % m]);
    ll c = cross(A[(i + 1) % n] - A[i % n],
                 B[(j + 1) % m] - B[j % m]);
    bool di = j == m || (i < n && c >= 0); // take A's edge
    bool dj = i == n || (j < m && c <= 0); // take B's edge
    i += di, j += dj;
  }
  return C;
}
