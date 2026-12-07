// 0-base, simple graph; returns the colour of each edge in
// [0, Delta]; O(nm) time, O(n * Delta) memory
vector<int> vizing(int n, const vector<pair<int, int>> &E) {
  vector<int> deg(n + 1), mex(n), fan(n + 1), col(n + 1);
  for (auto [u, v] : E) deg[u]++, deg[v]++;
  int k = ranges::max(deg) + 1; // number of colours
  vector<vector<int>> adj(n, vector<int>(k, -1));
  vector<int> loc(k);
  for (auto [u, v] : E) { // adj[u][c]: u's neighbour by c
    loc.assign(k, 0); // fan[i] gets col[i] on rotation
    int c = mex[u], d, at = u, end = u, i = 0, m = 0;
    fan[0] = v;
    while (d = mex[v], !loc[d] && adj[u][d] >= 0)
      v = adj[u][d], loc[d] = ++m, col[m] = d, fan[m] = v;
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
  int m = E.size(); // pos[v]: colour of edge u-v
  vector<int> ans(m), pos(n);
  vector<vector<int>> out(n);
  FOR (i, 0, m - 1) out[min(E[i].F, E[i].S)].pb(i);
  FOR (u, 0, n - 1) {
    FOR (c, 0, k - 1) if (int v = adj[u][c]; v > u)
      pos[v] = c;
    for (int i : out[u]) ans[i] = pos[E[i].F ^ E[i].S ^ u];
  }
  return ans;
}
