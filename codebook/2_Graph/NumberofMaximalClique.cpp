struct BronKerbosch { // 1-base, n < N; popcnt pragma
  // time ~ answer, worst 3^(n/3); N % 64 == 0 is fastest
  int n, cnt; bitset<N> g[N];
  BronKerbosch(int n) : n(n) {}
  void add_edge(int u, int v) { g[u][v] = g[v][u] = 1; }
  void dfs(bitset<N> P, bitset<N> X) {
    if (P.none()) { cnt += X.none(); return; }
    int u = 0, best = -1; auto R = P | X;
    for (int w = R._Find_first(); w < N; w = R._Find_next(w))
      if (int c = (P & g[w]).count(); c > best)
        best = c, u = w;
    auto C = P & ~g[u]; // pivot u: skip its neighbours
    for (int v = C._Find_first(); v < N; v = C._Find_next(v))
      dfs(P & g[v], X & g[v]), P[v] = 0, X[v] = 1;
  }
  int solve() {
    bitset<N> P; FOR (i, 1, n) P[i] = 1;
    cnt = 0, dfs(P, {});
    return cnt;
  }
};
