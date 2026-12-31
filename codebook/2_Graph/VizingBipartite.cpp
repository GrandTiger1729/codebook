// 0-base, simple graph; returns the colour of each edge in
// [0, Delta]; O(nm) time, O(n * Delta) memory. L > 0:
// bipartite with sides [0, L), [L, n), multi-edges ok,
// colours in [0, Delta), O(m (n + Delta)) time, O(m) memory
vector<int> vizing(int n, vector<pair<int, int>> E,
  int L = 0) {
  bool bip = L > 0;
  vector<int> deg(n + 1);
  for (auto [u, v] : E) deg[u]++, deg[v]++;
  int k = ranges::max(deg) + !bip; // number of colours
  if (bip) { // pack each side into groups of degree sum <= k
    vector<int> g(n); int t = 0;
    for (int i = 0, s = 0; i < n; i++) {
      if (!i || i == L || s + deg[i] > k) t++, s = 0;
      s += deg[i], g[i] = t - 1;
    }
    for (auto &[u, v] : E) u = g[u], v = g[v];
    n = t;
  }
  vector<int> mex(n), fan(n + 1), col(n + 1);
  vector<vector<int>> adj(n, vector<int>(k, -1));
  vector<int> loc(k);
  auto P = E; // random order: no adversarial input
  ranges::shuffle(P, mt19937(random_device{}()));
  for (auto [u, v] : P) { // adj[u][c]: u's neighbour by c
    loc.assign(k, 0); // fan[i] gets col[i] on rotation
    int c = mex[u], d, at = u, end = u, i = 0, m = 0;
    fan[0] = v;
    while (d = mex[v], !bip && !loc[d] && adj[u][d] >= 0)
      v = adj[u][d], loc[d] = ++m, col[m] = d, fan[m] = v;
    if (bip && adj[v][c] < 0) d = c; // c free at both
    col[loc[d]] = c;
    for (int cd = d; at >= 0; cd ^= c ^ d, at = adj[at][cd])
      swap(adj[at][cd], adj[end = at][cd ^ c ^ d]); // c<->d
    while (adj[fan[i]][d] >= 0) {
      int l = fan[i], r = fan[++i], e = col[i];
      adj[u][e] = l, adj[l][e] = u;
      adj[r][e] = -1, mex[r] = e;
    }
    adj[u][d] = fan[i], adj[fan[i]][d] = u;
    for (int y : {fan[0], u, end})
      for (int &z = mex[y], t = k; t-- && adj[y][z] >= 0; )
        z = (z + 1) % k; // any free colour works
  }
  int m = E.size(); // pos[v]: list of colours of u-v edges
  vector<int> ans(m), pos(n, -1), nx(k);
  vector<vector<int>> out(n);
  FOR (i, 0, m - 1) out[min(E[i].F, E[i].S)].pb(i);
  FOR (u, 0, n - 1) {
    FOR (c, 0, k - 1) if (int v = adj[u][c]; v > u)
      nx[c] = pos[v], pos[v] = c;
    for (int i : out[u]) {
      int &p = pos[E[i].F ^ E[i].S ^ u];
      ans[i] = p, p = nx[p];
    }
  }
  return ans;
}
