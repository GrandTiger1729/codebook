#include "prelude.h"
#include "stress.h"
const int N = 14;
#include "2_Graph/ChromaticNumber.cpp"

int adj[N], n, dp[1 << N];
bool ind[1 << N];
int main() {
  int cases = 0;
  for (int it = 0; it < 3000; it++) {
    n = rnd(1, it % 10 ? 10 : N);
    int dens = rnd(0, 100);
    Chromatic g(n);
    FOR (i, 0, n - 1) adj[i] = 0;
    FOR (i, 0, n - 1) FOR (j, i + 1, n - 1) if (rnd(0, 99) < dens)
      g.add_edge(i, j), adj[i] |= 1 << j, adj[j] |= 1 << i;
    ind[0] = 1;
    FOR (S, 1, (1 << n) - 1) { int v = __builtin_ctz(S); ind[S] = ind[S ^ 1 << v] && !(adj[v] & S); }
    dp[0] = 0;
    FOR (S, 1, (1 << n) - 1) {
      int v = __builtin_ctz(S), r = S ^ 1 << v; dp[S] = 1e9;
      for (int T = r;; T = (T - 1) & r) { // colour class containing v
        if (ind[T | 1 << v]) dp[S] = min(dp[S], dp[r & ~T] + 1);
        if (!T) break;
      }
    }
    int got = g.solve();
    if (got != dp[(1 << n) - 1]) printf("n=%d want %d got %d\n", n, dp[(1 << n) - 1], got), fflush(stdout), assert(0);
    cases++;
  }
  printf("%d graphs, n<=%d\n", cases, N);
}
