struct Matching { // 0-base, O(nm a(n))
  int n; vector<int> match, ex, ey;
  vector<vector<int>> G;
  Matching(int _n) : n(_n), match(n + 1, n), ex(n), ey(n),
    G(n) {}
  void add_edge(int u, int v)
  { G[u].pb(v), G[v].pb(u); }
  void flip(int x, int y) {
    int z = exchange(match[x], y);
    if (match[z] == x)
      flip(ex[x], ey[x]), flip(ey[x], ex[x]);
  }
  bool Bfs(int r) {
    vector<int> bl(n + 1), q{-1, r}, f{0, 1};
    bl[r] = 1;
    auto B = [&](int v) {
      int &k = bl[v];
      while (k != f[k]) k = f[k] = f[f[k]];
      return k;
    };
    for (int i = 1; i < (int)q.size(); i++)
      for (int x = q[i]; int y : G[x])
        while (B(y) ? B(x) != B(y) : !B(match[y])) {
          int k = B(y) ? max(B(x), B(y)) : 0;
          int u = k ? q[k] : y, z = match[u];
          if (z == n) {
            flip(x, y), match[y] = x;
            return true;
          }
          ex[z] = x, ey[z] = y;
          bl[z] = k ? k : (int)q.size();
          q.pb(z), f.pb(f.size());
          if (k) f[k] = B(ex[u]);
        }
    return false;
  }
  int solve() {
    int ans = 0;
    FOR (x, 0, n - 1) if (match[x] == n) ans += Bfs(x);
    return ans;
  } // match[x] == n means not matched
};
