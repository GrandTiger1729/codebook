struct MaxClique { // 0-base, fast when n <= 100
  int n, ans, q, sol[N], cur[N], d[N]; // sol[0, ans)
  bitset<N> G[N], cs[N];
  MaxClique(int n) : n(n) {}
  void add_edge(int u, int v) { G[u][v] = G[v][u] = 1; }
  void dfs(vector<int> &r, int l, bitset<N> mask) {
    if (l < 4) {
      for (int i : r) d[i] = (G[i] & mask).count();
      sort(r.begin(), r.end(),
        [&](int x, int y) { return d[x] > d[y]; });
    }
    vector<int> c(r.size()); // colour bound of r[i]
    int lft = max(ans - q + 1, 1), rgt = 1, tp = 0;
    cs[1].reset(), cs[2].reset();
    for (int p : r) {
      int k = 1;
      while ((cs[k] & G[p]).any()) ++k;
      if (k > rgt) cs[++rgt + 1].reset();
      cs[k][p] = 1;
      if (k < lft) r[tp++] = p;
    }
    FOR (k, lft, rgt) for (int p = cs[k]._Find_first();
      p < N; p = cs[k]._Find_next(p)) r[tp] = p, c[tp++] = k;
    while (r.size()) {
      int p = r.back(); r.pop_back(), mask[p] = 0;
      if (q + c.back() <= ans) return;
      cur[q++] = p;
      vector<int> nr;
      for (int i : r) if (G[p][i]) nr.pb(i);
      if (nr.size()) dfs(nr, l + 1, mask & G[p]);
      else if (q > ans) ans = q, copy_n(cur, q, sol);
      c.pop_back(), --q;
    }
  }
  int solve() {
    vector<int> r(n); iota(r.begin(), r.end(), 0);
    ans = q = 0, dfs(r, 0, bitset<N>(string(n, '1')));
    return ans;
  }
};
