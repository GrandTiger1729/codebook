// f: undirected edges added both ways; returns {u, v, cut}
vector<array<int, 3>> GomoryHu(BoundedFlow &f, int n) {
  vector<array<int, 3>> tree; vector<int> g(n);
  FOR (i, 1, n - 1) {
    FOR (u, 0, n - 1) for (auto &e : f.G[u]) e.flow = 0;
    tree.push_back({i, g[i], f.maxflow(i, g[i])});
    FOR (j, i + 1, n - 1)
      if (g[j] == g[i] && f.dis[j] != -1) g[j] = i;
  }
  return tree;
}
