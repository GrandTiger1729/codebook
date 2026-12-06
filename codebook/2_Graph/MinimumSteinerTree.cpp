struct SteinerTree { // 0-base, need INF
  int n, from[1 << T][N], eid[1 << T][N];
  ll dp[1 << T][N], vcst[N]; // vertex cost
  vector<tuple<int, ll, int>> g[N]; // (to, w, id)
  vector<int> ans; // edge ids, set by solve()
  void init(int _n) {
    n = _n;
    FOR (i, 0, n - 1) g[i].clear(), vcst[i] = 0;
  }
  void add_edge(int u, int v, ll w, int id = -1) {
    g[u].pb(v, w, id);
  }
  void walk(int msk, int i) { // from: 0 base case,
    int f = from[msk][i]; // s > 0 split, -j - 1 from j
    if (!f) return;
    if (f > 0) walk(f, i), walk(msk ^ f, i);
    else ans.pb(eid[msk][i]), walk(msk, -f - 1);
  }
  ll solve(const vector<int>& ter) {
    int t = (int)ter.size(), full = (1 << t) - 1;
    FOR (i, 0, full)
      fill_n(dp[i], n, INF), fill_n(from[i], n, 0);
    copy_n(vcst, n, dp[0]);
    FOR (msk, 1, full) {
      if (!(msk & (msk - 1))) {
        int w = ter[__lg(msk)];
        dp[msk][w] = vcst[w];
      }
      ll *d = dp[msk];
      FOR (i, 0, n - 1)
        for (int s = (msk - 1) & msk; s; --s &= msk)
          if (ll v = dp[s][i] + dp[msk ^ s][i] - vcst[i];
              v < d[i]) d[i] = v, from[msk][i] = s;
      priority_queue<pair<ll, int>> pq; // all d[j] at once
      FOR (i, 0, n - 1) if (d[i] < INF) pq.emplace(-d[i], i);
      while (pq.size()) {
        auto [dj, j] = pq.top(); pq.pop();
        if (-dj != d[j]) continue;
        for (auto [i, w, id] : g[j])
          if (ll v = d[j] + w + vcst[i]; v < d[i])
            d[i] = v, pq.emplace(-v, i),
            from[msk][i] = -j - 1, eid[msk][i] = id;
      }
    }
    ll *d = dp[full]; int b = min_element(d, d + n) - d;
    ans.clear(), walk(full, b);
    sort(ans.begin(), ans.end());
    ans.erase(unique(ans.begin(), ans.end()), ans.end());
    return d[b];
  }
}; // O(V 3^T + 2^T (V + E) log(V + E))
