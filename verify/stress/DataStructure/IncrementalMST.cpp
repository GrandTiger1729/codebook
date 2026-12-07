#include "prelude.h"
#include "stress.h"
#include "3_Data_Structure/IncrementalMST.cpp"
// BottleneckTree(n): add_edge(x, y, c) returns the cost leaving the MST (c if the new edge
// does not enter, INF if x and y were not connected); query(x, y) = minimax path cost or INF.
// Reference: D[u][v] = minimax path cost, updated exactly per edge (a best path uses the new
// edge at most once). Small cases also check the running MST total against Kruskal.
struct Ref {
  int n; vector<vector<ll>> D; vector<array<int, 3>> E;
  Ref(int n) : n(n), D(n, vector<ll>(n, INF)) { FOR (i, 0, n - 1) D[i][i] = -1; }
  int add(int x, int y, int c) {
    ll b = D[x][y]; // INF if disconnected
    vector<vector<ll>> N = D;
    FOR (u, 0, n - 1) FOR (v, 0, n - 1)
      N[u][v] = min({D[u][v], max({D[u][x], (ll)c, D[y][v]}), max({D[u][y], (ll)c, D[x][v]})});
    D = N; E.push_back({c, x, y});
    return b >= INF ? INF : (int)max(b, (ll)c);
  }
  ll kruskal() {
    auto e = E; sort(e.begin(), e.end());
    vector<int> p(n); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int v) { return p[v] == v ? v : p[v] = f(p[v]); };
    ll s = 0;
    for (auto [c, x, y] : e) if (f(x) != f(y)) p[f(x)] = f(y), s += c;
    return s;
  }
};
int main() {
  ll adds = 0, queries = 0;
  FOR (it, 1, 30000) { // small: many ties, MST total checked
    int n = rnd(2, 8), cmax = it % 3 == 0 ? 2 : it % 3 == 1 ? 20 : INF - 1;
    BottleneckTree bt(n); Ref ref(n); ll total = 0;
    int ops = rnd(1, 40);
    while (ops--) {
      int x = rnd(0, n - 1), y = rnd(0, n - 2); if (y >= x) y++;
      if (rnd(0, 2)) {
        int c = rnd(0, cmax), r = bt.add_edge(x, y, c), w = ref.add(x, y, c);
        if (r != w) printf("add n=%d (%d,%d,%d): got %d want %d\n", n, x, y, c, r, w), fflush(stdout), assert(0);
        total += r == INF ? c : c - r;
        assert(total == ref.kruskal());
        adds++;
      } else {
        int q = bt.query(x, y), w = (int)min(ref.D[x][y], (ll)INF);
        if (q != w) printf("query n=%d (%d,%d): got %d want %d\n", n, x, y, q, w), fflush(stdout), assert(0);
        queries++;
      }
    }
  }
  FOR (it, 1, 40) { // medium: n <= 120, all pairs queried at the end
    int n = rnd(2, 120), m = rnd(1, 3 * n), cmax = it % 2 ? 5 : INF - 1;
    BottleneckTree bt(n); Ref ref(n);
    FOR (k, 1, m) {
      int x = rnd(0, n - 1), y = rnd(0, n - 2); if (y >= x) y++;
      int c = rnd(0, cmax);
      assert(bt.add_edge(x, y, c) == ref.add(x, y, c)); adds++;
      FOR (t, 1, 3) {
        int u = rnd(0, n - 1), v = rnd(0, n - 2); if (v >= u) v++;
        assert(bt.query(u, v) == (int)min(ref.D[u][v], (ll)INF)); queries++;
      }
    }
    FOR (u, 0, n - 1) FOR (v, 0, n - 1) if (u != v)
      assert(bt.query(u, v) == (int)min(ref.D[u][v], (ll)INF)), queries++;
  }
  // speed: inputs where a wrong access loop (rotate on up / skip on down only, or no case (C))
  // takes ~4-8 s at n = 2^16 instead of ~1 ms; answers checked too
  double worst = 0;
  FOR (w, 0, 2) {
    int n = 1 << 16; BottleneckTree bt(n);
    auto t0 = chrono::steady_clock::now();
    if (w == 0) { // path, decreasing costs, queried in order
      FOR (i, 0, n - 2) bt.add_edge(i, i + 1, n - i);
      FOR (i, 0, n - 2) assert(bt.query(i, i + 1) == n - i);
    } else if (w == 1) { // path, increasing costs, queried from the far end
      FOR (i, 0, n - 2) bt.add_edge(i, i + 1, i + 1);
      FOR (i, 0, n - 2) assert(bt.query(n - 1 - i, n - 2 - i) == n - 1 - i);
    } else { // star v - 0 with cost v, accessed in order
      FOR (v, 1, n - 1) bt.add_edge(v, 0, v);
      FOR (v, 1, n - 2) assert(bt.query(v, v + 1) == v + 1);
    }
    double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
    if (ms > 2000) printf("too slow: input %d took %.0f ms\n", w, ms), fflush(stdout), assert(0);
    worst = max(worst, ms); queries += n - 1, adds += n - 1;
  }
  printf("IncrementalMST: %lld add_edge + %lld query vs exact minimax matrix (30000 small with Kruskal total, "
         "40 medium n<=120); 3 slow-loop inputs n=2^16, worst %.0f ms\n", adds, queries, worst);
}
