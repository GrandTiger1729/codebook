struct DominatorTree { // 1-base, need adj
  int n, dfcnt = 0;
  vector<int> dfn, idom; // idom[v]: 0 for root / unreached
  vector<int> id{0}, pa, semi, best;
  vector<vector<int>> rG, bkt;
  DominatorTree() {}
  DominatorTree(int n) : n(n), dfn(n + 1), idom(dfn),
    pa(dfn), semi(dfn), best(dfn), rG(n + 1), bkt(n + 1) {}
  void dfs(int u) {
    id.pb(u), dfn[u] = semi[u] = ++dfcnt, best[u] = u;
    for (int v : adj[u]) {
      rG[v].pb(u);
      if (!dfn[v]) pa[v] = u, dfs(v);
    }
  }
  int find(int x) {
    if (dfn[pa[x]] > dfcnt) {
      int v = find(pa[x]);
      if (semi[v] < semi[best[x]]) best[x] = v;
      pa[x] = pa[pa[x]];
    }
    return best[x];
  }
  void work(int root) {
    for (dfs(root); dfcnt; dfcnt--) {
      int x = id[dfcnt];
      for (int y : rG[x])
        semi[x] = min(semi[x], semi[find(y)]);
      for (int y : bkt[dfcnt]) idom[y] = find(y);
      bkt[semi[x]].pb(x);
    }
    for (int x : id)
      idom[x] = idom[x] == x ? id[semi[x]] : idom[idom[x]];
  } // tree: FOR (v, 1, n) if (idom[v]) tree[idom[v]].pb(v);
};
