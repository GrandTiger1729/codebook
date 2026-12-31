// 1-based; add_edge(u, v, w) needs w > 0 (0 = no edge)
// solve(): {weight, size}; match[u]: partner, 0 if none
struct WeightGraph { // O(n^3)
  int n, nx, m; vector<int> st, match, slk, t;
  struct edge { int u, v, w; }; vector<vector<edge>> g;
  vector<ll> lab; vector<vector<int>> flo;
  WeightGraph(int n_) : n(n_), nx(n + n / 2 + 1),
    g(nx, vector<edge>(nx)), lab(nx), flo(nx)
  { FOR (i, 0, n) FOR (j, 0, n) g[i][j] = {i, j, 0}; }
  void add_edge(int u, int v, int c)
  { if (u != v) g[u][v].w = g[v][u].w = max(g[u][v].w, c); }
  ll E(int x, int y) {
    auto &e = g[x][y];
    return lab[e.u] + lab[e.v] - 2LL * e.w;
  }
  void mark(int x, int a) {
    t[x] = a, slk[x] = -1;
    FOR (y, 0, m - 1)
      if (st[y] == y && x != y && a + t[y] > 0) {
        int u = a ? x : y, v = a ? y : x;
        if (slk[v] < 0 || E(u, v) < E(slk[v], v)) slk[v] = u;
      }
  }
  void set_st(int x, int b)
  { st[x] = b; for (int y : flo[x]) set_st(y, b); }
  void set_match(int x, int y, bool flip = true) {
    if (flip && x) match[x] = g[x][y].v;
    if (x <= n) return;
    auto &a = flo[x]; st[x] = -1;
    for (int u : a) set_st(u, u);
    int k = ranges::find(a, st[g[x][y].u]) - a.begin();
    if (k % 2)
      reverse(a.begin() + 1, a.end()), k = a.size() - k;
    if (flip) {
      FOR (i, 0, k - 1) set_match(a[i], a[i ^ 1]);
      set_match(a[k], y), ranges::rotate(a, a.begin() + k);
      set_st(x, x);
    } else FOR (i, 0, ssize(a) - 1)
      if (i > k || i % 2) mark(a[i], i < k);
      else t[a[i]] = -1, slk[a[i]] = i == k ? y : a[i + 1];
  }
  vector<int> path(int x) {
    vector<int> a{x};
    while ((x = st[t[x] < 0 ? slk[x] : match[x]])) a.pb(x);
    return a;
  }
  void grow(int r) {
    slk.assign(nx, r), t.assign(nx, 0);
    t[r] = 1, slk[r] = -1;
    for (;;) {
      int v = 0; ll d = E(slk[0], 0);
      FOR (x, 0, m - 1)
        if (st[x] == x && (~t[x] ? ~slk[x] : x > n)) {
          ll z = t[x] < 0 ? lab[x]
            : E(slk[x], x) / (1 + t[x]);
          if (z < d) d = z, v = x;
        }
      FOR (x, 1, n) lab[x] -= d * t[st[x]];
      FOR (x, n + 1, m - 1)
        if (st[x] == x) lab[x] += d * t[x];
      if (t[v] < 0) set_match(v, slk[v], false);
      else if (!t[v] && match[v])
        t[v] = -1, mark(st[match[v]], 1);
      else {
        auto a = path(st[slk[v]]), c = path(v); int o = -1;
        while (a.size() && c.size() && a.back() == c.back())
          o = a.back(), a.pop_back(), c.pop_back();
        c.insert(c.begin(), a.rbegin(), a.rend());
        if (o < 0) {
          FOR (i, 0, ssize(c) - 1) set_match(c[i], c[i ^ 1]);
          return;
        }
        int b = n + 1; while (st[b] >= 0) b++;
        m = max(m, b + 1), lab[b] = 0, match[b] = match[o];
        c.insert(c.begin(), o), flo[b].swap(c), set_st(b, b);
        for (int x : flo[b]) FOR (y, 0, m - 1)
          if (x == o || E(x, y) < E(b, y))
            g[b][y] = g[x][y], g[y][b] = g[y][x];
        mark(b, 1);
      }
    }
  }
  pair<ll, int> solve() {
    m = n + 1, st.assign(nx, -1), match.assign(nx, 0);
    FOR (i, 0, n)
      st[i] = i, lab[i] = ranges::max(g[i], {}, &edge::w).w;
    FOR (i, 1, n) if (!match[i] && lab[i]) grow(i);
    ll tot = 0; int cnt = 0;
    FOR (u, 1, n)
      if (int v = match[u]; u < v) tot += g[u][v].w, cnt++;
    return {tot, cnt};
  }
};
