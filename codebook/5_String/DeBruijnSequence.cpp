// alphabet over [0, c); k distinct windows of length n
// len n + k - 1; if k = c^n, first c^n form a cyclic seq
vector<int> de_bruijn(int c, int n, int k) { // k <= c^n
  vector<int> a(n + 1), res;
  auto dfs = [&](auto self, int t, int p) -> void {
    if ((int)res.size() >= n + k - 1) return;
    if (t > n) {
      if (n % p == 0) FOR (i, 1, p) res.pb(a[i]);
      return;
    }
    a[t] = a[t - p], self(self, t + 1, p);
    FOR (j, a[t - p] + 1, c - 1)
      a[t] = j, self(self, t + 1, t);
  };
  dfs(dfs, 1, 1);
  res.resize(n + k - 1);
  return res;
} // O(k + nc)
