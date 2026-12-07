// max weight common independent set of matroids M1, M2
// on {0..n-1} of size k (default: max size); returns
// taken, taken[i] = 0 or 1. Unweighted: w = 0.
// Each matroid has, for the taken set S:
//   build(s): S = s, called once per round
//   can_add(y, x = -1): is S + y - x independent?
// O(r n^3) can_add calls worst case, r = answer size.
template <class M1, class M2>
vector<int> matroid_isect(int n, M1 &m1, M2 &m2,
                          vector<ll> w, int k = INT_MAX) {
  vector<int> taken(n, 0);
  for (int sz = 0; sz < k; sz++) {
    m1.build(taken), m2.build(taken);
    vector<int> from(n, -2), sink(n); // -2 unseen, -1 source
    vector<pair<ll, int>> d(n); // (cost, #edges)
    auto cost = [&](int v)
    { return taken[v] ? w[v] : -w[v]; };
    auto edge = [&](int u, int v) { // u -> v?
      if (taken[u] == taken[v]) return false;
      return taken[u] ? m1.can_add(v, u) : m2.can_add(u, v);
    };
    queue<int> q;
    vector<int> inq(n);
    FOR (y, 0, n - 1) if (!taken[y]) {
      sink[y] = m2.can_add(y);
      if (!m1.can_add(y)) continue;
      from[y] = -1, d[y] = {cost(y), 0};
      inq[y] = 1, q.push(y);
    }
    while (!q.empty()) { // SPFA
      int u = q.front();
      q.pop(), inq[u] = 0;
      FOR (v, 0, n - 1) {
        pair<ll, int> nd(d[u].F + cost(v), d[u].S + 1);
        if ((from[v] == -2 || nd < d[v]) && edge(u, v)) {
          from[v] = u, d[v] = nd;
          if (!inq[v]) inq[v] = 1, q.push(v);
        }
      }
    }
    int t = -1;
    FOR (y, 0, n - 1) if (sink[y] && from[y] != -2)
      if (t < 0 || d[y] < d[t]) t = y;
    if (t < 0) break;
    for (int v = t; v != -1; v = from[v]) taken[v] ^= 1;
  }
  return taken;
}
// Unweighted: BFS, drop d/cost; push v only if
// from[v] == -2, stop at the first popped sink.
struct ColorMat { // <= cap[c] chosen of colour c
  vector<int> col, cap, cnt;
  ColorMat(vector<int> col, vector<int> cap)
    : col(col), cap(cap) {}
  void build(const vector<int> &s) {
    cnt.assign(cap.size(), 0);
    FOR (i, 0, (int)s.size() - 1) if (s[i]) cnt[col[i]]++;
  }
  bool can_add(int y, int x = -1) {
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
  bool can_add(int y, int x = -1) {
    auto [a, b] = e[y];
    if (root[a] != root[b]) return 1;
    if (x < 0) return 0;
    auto [up, low] = e[x];
    if (dfn[up] > dfn[low]) swap(up, low);
    return in_sub(low, a) != in_sub(low, b); // x on a-b path
  }
};
