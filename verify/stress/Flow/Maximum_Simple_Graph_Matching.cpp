#include "prelude.h"
#include "stress.h"
#include "4_Flow_Matching/Maximum_Simple_Graph_Matching.cpp"
// Random multigraphs n <= 14 (self-loops dropped, odd cycles likely): solve()
// vs bitmask DP, match[] must be a symmetric matching on real edges of that
// size. Then timing on n = 500: dense random, and many odd cycles sharing a
// path (blossom-heavy).
int main() {
  int cases = 0;
  FOR (it, 1, 30000) {
    int n = rnd(0, 14), m = n ? rnd(0, n * n / 2 + 3) : 0;
    Matching g(n);
    set<pair<int, int>> E;
    vector<int> adj(n);
    FOR (i, 1, m) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      if (u == v) continue;
      g.add_edge(u, v), E.insert({u, v}), E.insert({v, u});
      adj[u] |= 1 << v, adj[v] |= 1 << u;
    }
    vector<int> dp(1 << n, 0); // max matching inside mask
    FOR (S, 1, (1 << n) - 1) {
      int u = __builtin_ctz(S), R = S ^ (1 << u);
      dp[S] = dp[R];
      for (int T = adj[u] & R; T; T &= T - 1)
        dp[S] = max(dp[S], 1 + dp[R ^ (T & -T)]);
    }
    int got = g.solve(), cnt = 0;
    assert(got == dp[(1 << n) - 1]);
    FOR (x, 0, n - 1) if (g.match[x] != n) {
      int y = g.match[x];
      assert(y >= 0 && y < n && g.match[y] == x && E.count({x, y}));
      cnt++;
    }
    assert(cnt == 2 * got);
    cases++;
  }
  auto t0 = clock();
  { // dense random
    int n = 500; Matching g(n);
    FOR (i, 1, 124750) g.add_edge(rnd(0, n - 1), rnd(0, n - 1));
    assert(g.solve() == 250);
  }
  { // triangles hanging off a long path: many blossoms per search
    int n = 501; Matching g(n);
    FOR (i, 0, 165) {
      int a = 3 * i, b = a + 1, c = a + 2;
      g.add_edge(a, b), g.add_edge(b, c), g.add_edge(c, a);
      if (i) g.add_edge(a, a - 3);
    }
    g.add_edge(498, 499), g.add_edge(499, 500);
    g.solve();
  }
  double sec = double(clock() - t0) / CLOCKS_PER_SEC;
  printf("%d cases ok; n = 500 timing %.3fs\n", cases, sec);
}
