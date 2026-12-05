struct MaxClique { // 0-base, n <= N, fast when n <= 150
  int n, ans; bitset<N> G[N], adj[N]; vector<int> cur, sol;
  MaxClique(int n) : n(n) {}
  void add_edge(int u, int v) { G[u][v] = G[v][u] = 1; }
  void dfs(bitset<N> P) {
    vector<pair<int, int>> ord; // {v, colour}, by colour
    int lo = ans - (int)cur.size() + 1;
    bitset<N> U = P;
    for (int k = 1; U.any(); k++)
      for (auto Q = U; Q.any();) {
        int v = Q._Find_first();
        Q &= ~adj[v], Q[v] = U[v] = 0;
        if (k >= lo) ord.pb(v, k);
      }
    for (int i = ord.size() - 1; i >= 0; i--) {
      auto [v, k] = ord[i];
      if ((int)cur.size() + k <= ans) return;
      cur.pb(v);
      if (auto Q = P & adj[v]; Q.any()) dfs(Q);
      else if ((int)cur.size() > ans)
        ans = cur.size(), sol = cur;
      cur.pop_back(), P[v] = 0;
    }
  }
  int solve() { // relabel: larger degree, smaller index
    vector<int> id(n); iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](int a, int b)
      { return G[a].count() > G[b].count(); });
    FOR (i, 0, n - 1) FOR (j, 0, n - 1)
      adj[i][j] = G[id[i]][id[j]];
    bitset<N> P; FOR (i, 0, n - 1) P[i] = 1;
    ans = 0, cur.clear(), sol.clear(), dfs(P);
    for (int &v : sol) v = id[v];
    return ans;
  }
};
