// max common independent set of two matroids on
// {0..n-1}. Each matroid provides
//   void build(const vector<int> &s) // s[i]: i in S?
//   bool ind(int x, int y) // S - x + y independent?
//                          // x = -1 means just S + y
// O(r) rounds, each O(n^2) oracle calls. Weighted ver:
// replace the BFS with Bellman-Ford minimising
// (sum of w(x), x in S / -w(y), y not in S; #edges).
template <class M1, class M2>
vector<int> matroid_isect(int n, M1 &m1, M2 &m2) {
  vector<int> sel(n, 0);
  while (1) {
    m1.build(sel), m2.build(sel);
    vector<int> pre(n, -2), q;
    FOR (y, 0, n - 1)
      if (!sel[y] && m1.ind(-1, y)) pre[y] = -1, q.pb(y);
    int t = -1;
    for (int h = 0; h < (int)q.size(); h++) {
      int u = q[h];
      if (!sel[u] && m2.ind(-1, u)) {
        t = u;
        break;
      }
      FOR (v, 0, n - 1) if (pre[v] == -2)
        if (sel[u] ? !sel[v] && m1.ind(u, v)
                   : sel[v] && m2.ind(v, u))
          pre[v] = u, q.pb(v);
    }
    if (t < 0) return sel;
    for (int v = t; v != -1; v = pre[v]) sel[v] ^= 1;
  }
}
struct ColorMat { // <= cap[c] chosen of colour c
  vector<int> col, cap, cnt;
  ColorMat(vector<int> col, vector<int> cap)
    : col(col), cap(cap) {}
  void build(const vector<int> &s) {
    cnt.assign(cap.size(), 0);
    FOR (i, 0, (int)s.size() - 1) if (s[i]) cnt[col[i]]++;
  }
  bool ind(int x, int y) {
    int c = cnt[col[y]];
    if (x >= 0 && col[x] == col[y]) c--;
    return c < cap[col[y]];
  }
};
struct GraphMat { // chosen edges form a forest
  int n, dfcnt;
  vector<pair<int, int>> e;
  vector<int> root, dfn, out;
  vector<vector<int>> g;
  GraphMat(int n, vector<pair<int, int>> e) : n(n), e(e) {}
  void dfs(int u, int pa, int r) {
    root[u] = r, dfn[u] = dfcnt++;
    for (int v : g[u]) if (v != pa) dfs(v, u, r);
    out[u] = dfcnt;
  }
  void build(const vector<int> &s) {
    g.assign(n, {}), root.assign(n, -1), dfn = out = root;
    FOR (i, 0, (int)e.size() - 1) if (s[i])
      g[e[i].F].pb(e[i].S), g[e[i].S].pb(e[i].F);
    dfcnt = 0;
    FOR (u, 0, n - 1) if (root[u] < 0) dfs(u, -1, u);
  }
  bool in_sub(int u, int v) { // v in subtree of u?
    return dfn[u] <= dfn[v] && dfn[v] < out[u];
  }
  bool ind(int x, int y) {
    auto [a, b] = e[y];
    if (root[a] != root[b]) return 1;
    if (x < 0) return 0;
    auto [up, low] = e[x];
    if (dfn[up] > dfn[low]) swap(up, low);
    return in_sub(low, a) != in_sub(low, b); // x on a-b path
  }
};
