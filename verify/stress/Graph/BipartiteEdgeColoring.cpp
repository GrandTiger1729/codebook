#include "prelude.h"
#include "stress.h"
#include "2_Graph/BipartiteEdgeColoring.cpp"
int main() {
  int cases = 0, multi = 0;
  FOR (it, 1, 200000) {
    int L = rnd(1, 7), R = rnd(1, 7), m = rnd(0, it % 3 ? 20 : 60);
    vector<pair<int, int>> E(m);
    for (auto &[a, b] : E) a = rnd(0, L - 1), b = rnd(0, R - 1);
    if (it % 5 == 0) FOR (i, 0, m - 1) E[i] = E[rnd(0, i)]; // many multi-edges
    vector<int> dl(L), dr(R); for (auto [a, b] : E) dl[a]++, dr[b]++;
    int k = m ? max(ranges::max(dl), ranges::max(dr)) : 0;
    auto col = bipartiteEdgeColoring(L, R, E);
    assert((int)col.size() == m);
    set<pair<int, int>> seen;
    FOR (i, 0, m - 1) {
      assert(0 <= col[i] && col[i] < k);
      assert(seen.insert({E[i].F, col[i]}).S);
      assert(seen.insert({100 + E[i].S, col[i]}).S);
    }
    multi += set(E.begin(), E.end()).size() < E.size();
    cases++;
  }
  printf("%d cases (%d with multi-edges): proper, colours < Delta\n", cases, multi);
}
