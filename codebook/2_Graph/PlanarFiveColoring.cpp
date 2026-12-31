// simple planar graph, 0-base; returns col[v] in [0, 5),
// or {} if stuck (=> not planar; converse fails); O(n)
vector<int> five_color(int n, vector<vector<int>> adj) {
  vector<int> deg(n), rep(n, -1), col(n), ord, q, mark(n);
  vector<bool> dead(n), in(n);
  auto live = [&](int u) -> vector<int> & {
    erase_if(adj[u], [&](int w) { return dead[w]; });
    return adj[u];
  };
  auto push = [&](int u) { if (!in[u]) q.pb(u), in[u] = 1; };
  auto touch = [&](int u) {
    push(u);
    if (deg[u] == 11)
      for (int w : live(u)) if (deg[w] == 5) push(w);
  };
  FOR (v, 0, n - 1) deg[v] = adj[v].size(), push(v);
  for (int stamp = 0; q.size(); ) {
    int v = q.back(), x = -1, y = -1;
    q.pop_back(), in[v] = 0;
    if (dead[v] || deg[v] > 5) continue;
    auto &a = live(v);
    if (deg[v] == 5) FOR (i, 0, 4)
      if (x < 0 && deg[a[i]] <= 11) {
        stamp++;
        for (int w : live(a[i])) mark[w] = stamp;
        FOR (j, i + 1, 4) if (x < 0 && mark[a[j]] != stamp &&
          deg[a[j]] <= 11) x = a[i], y = a[j];
      }
    if (deg[v] == 5 && x < 0) continue;
    dead[v] = 1, ord.pb(v);
    for (int u : a) deg[u]--, touch(u);
    if (x < 0) continue;
    dead[y] = 1, ord.pb(y), rep[y] = x;
    stamp++;
    for (int w : live(x)) mark[w] = stamp;
    for (int w : live(y)) {
      if (mark[w] == stamp) deg[w]--;
      else adj[x].pb(w), adj[w].pb(x), deg[x]++;
      touch(w);
    }
  }
  if ((int)ord.size() < n) return {};
  for (int i = n - 1; i >= 0; i--) {
    int v = ord[i], used = 0;
    for (int u : adj[v]) used |= 1 << col[u];
    if (rep[v] >= 0) col[v] = col[rep[v]];
    else col[v] = __builtin_ctz(~used);
  }
  return col;
}
