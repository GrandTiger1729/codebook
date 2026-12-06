struct DominatorTree { // 1-base, need adj
  int n, dfcnt = 0;
  vector<int> dfn, idom; // idom[v]: 0 for root / unreached
  vector<int> id, pa, semi, best; // index: dfn
  DominatorTree() {}
  DominatorTree(int n) : n(n), dfn(n + 1), idom(dfn),
    id(dfn), pa(dfn), semi(dfn), best(dfn) {}
  void dfs(int u) {
    id[dfn[u] = ++dfcnt] = u;
    for (int v : adj[u])
      if (!dfn[v]) dfs(v), pa[dfn[v]] = dfn[u];
  }
  int find(int y, int x) {
    if (y <= x) return y;
    int tmp = find(pa[y], x);
    if (semi[best[y]] > semi[best[pa[y]]])
      best[y] = best[pa[y]];
    return pa[y] = tmp;
  }
  void work(int root) {
    vector<int> dom(n + 1); // idom, index and value by dfn
    vector<vector<int>> rG(n + 1), bkt(n + 1);
    dfs(root);
    FOR (i, 1, dfcnt) for (int v : adj[id[i]])
      rG[dfn[v]].pb(i);
    FOR (i, 1, n) best[i] = semi[i] = i;
    for (int i = dfcnt; i > 1; i--) {
      for (int v : rG[i])
        find(v, i), semi[i] = min(semi[i], semi[best[v]]);
      bkt[semi[i]].pb(i);
      for (int v : bkt[pa[i]]) {
        find(v, pa[i]);
        dom[v] = semi[best[v]] == pa[i] ? pa[i] : best[v];
      }
      bkt[pa[i]].clear();
    }
    FOR (i, 2, dfcnt) {
      if (dom[i] != semi[i]) dom[i] = dom[dom[i]];
      idom[id[i]] = id[dom[i]];
    }
  } // tree: FOR (v, 1, n) if (idom[v]) tree[idom[v]].pb(v);
};
