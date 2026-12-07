#include "prelude.h"
#include "stress.h"
#include "2_Graph/Vizing_bipartite.cpp"

void check(int n, vector<pair<int, int>> &E, int L) { bool bip = L > 0;
  vector<int> deg(n);
  for (auto [u, v] : E) deg[u]++, deg[v]++;
  int D = n ? *max_element(deg.begin(), deg.end()) : 0;
  auto col = vizing(n, E, L);
  assert(col.size() == E.size());
  vector<set<int>> seen(n);
  FOR (i, 0, (int)E.size() - 1) {
    auto [u, v] = E[i];
    int c = col[i];
    assert(0 <= c && c < D + !bip);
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
    check(n, E, 0), cases++;
  }
  // bip = 1 on bipartite graphs: Delta colours (Konig)
  for (int it = 0; it < 20000; it++) {
    int n = it % 4 ? rnd(2, 12) : rnd(13, 104), l = rnd(1, n - 1), dens = rnd(0, 100);
    vector<pair<int, int>> E;
    FOR (i, 0, l - 1) FOR (j, l, n - 1) if (rnd(0, 99) < dens) rnd(0, 1) ? E.pb(i, j) : E.pb(j, i);
    shuffle(E.begin(), E.end(), rng);
    check(n, E, l), bcases++;
  }
  // bip = 1 on bipartite multigraphs (LC allows parallel edges)
  int mcases = 0;
  for (int it = 0; it < 20000; it++) {
    int n = it % 4 ? rnd(2, 12) : rnd(13, 104), l = rnd(1, n - 1), m = rnd(0, 4 * n);
    vector<pair<int, int>> E;
    FOR (i, 1, m) { int a = rnd(0, l - 1), b = rnd(l, n - 1); rnd(0, 1) ? E.pb(a, b) : E.pb(b, a); }
    if (it % 2) FOR (i, 1, m / 2) E.pb(E[rnd(0, (int)E.size() - 1)]); // force many duplicates
    shuffle(E.begin(), E.end(), rng);
    check(n, E, l), mcases++;
  }
  printf("%d bipartite multigraphs OK; ", mcases);
  printf("%d graphs, n<=104, proper & <= Delta+1 colours; %d bipartite with bip=1, <= Delta\n", cases, bcases);
}
