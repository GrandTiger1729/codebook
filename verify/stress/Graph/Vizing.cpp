#include "prelude.h"
#include "stress.h"
#include "2_Graph/Vizing.cpp"

void check(int n, vector<pair<int, int>> &E) {
  vector<int> deg(n);
  for (auto [u, v] : E) deg[u]++, deg[v]++;
  int D = n ? *max_element(deg.begin(), deg.end()) : 0;
  auto col = vizing(n, E);
  assert(col.size() == E.size());
  vector<set<int>> seen(n);
  FOR (i, 0, (int)E.size() - 1) {
    auto [u, v] = E[i];
    int c = col[i];
    assert(0 <= c && c < D + 1);
    assert(seen[u].insert(c).S && seen[v].insert(c).S);
  }
}

int main() {
  int cases = 0, bcases = 0;
  for (int it = 0; it < 20000; it++) {
    int n = it % 4 ? rnd(1, 12) : rnd(13, 104), dens = rnd(0, 100);
    vector<pair<int, int>> E;
    FOR (i, 0, n - 1) FOR (j, i + 1, n - 1) if (rnd(0, 99) < dens) rnd(0, 1) ? E.pb(i, j) : E.pb(j, i);
    shuffle(E.begin(), E.end(), rng);
    check(n, E), cases++;
  }
  // bipartite graphs too (still Delta + 1 colours; Delta: see Vizing_bipartite / BipartiteEdgeColoring)
  for (int it = 0; it < 20000; it++) {
    int n = it % 4 ? rnd(2, 12) : rnd(13, 104), l = rnd(1, n - 1), dens = rnd(0, 100);
    vector<pair<int, int>> E;
    FOR (i, 0, l - 1) FOR (j, l, n - 1) if (rnd(0, 99) < dens) rnd(0, 1) ? E.pb(i, j) : E.pb(j, i);
    shuffle(E.begin(), E.end(), rng);
    check(n, E), bcases++;
  }
  printf("%d graphs + %d bipartite graphs, n<=104, proper & <= Delta+1 colours\n", cases, bcases);
}
