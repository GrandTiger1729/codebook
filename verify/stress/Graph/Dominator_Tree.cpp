#include "prelude.h"
#include "stress.h"
const int N = 12;
vector<int> adj[N];
#include "2_Graph/Dominator_Tree.cpp"

int n, r;
vector<pair<int, int>> E;
vector<int> reach(int ban) { // vertices reachable from r avoiding ban
  vector<int> vis(n + 1);
  if (ban == r) return vis;
  vector<int> st{r};
  vis[r] = 1;
  while (st.size()) {
    int u = st.back(); st.pop_back();
    for (auto [a, b] : E)
      if (a == u && b != ban && !vis[b]) vis[b] = 1, st.pb(b);
  }
  return vis;
}

int main() {
  int cases = 0;
  FOR (it, 1, 60000) {
    n = rnd(1, 9), r = rnd(1, n);
    int m = rnd(0, n * n + 3);
    E.clear();
    FOR (i, 1, m) E.pb(rnd(1, n), rnd(1, n)); // multi-edges, loops
    FOR (i, 1, n) adj[i].clear();
    for (auto [u, v] : E) adj[u].pb(v);
    DominatorTree dt(n);
    dt.work(r);
    auto base = reach(0);
    FOR (v, 1, n) {
      int want = 0; // idom: the dominator that all others dominate
      if (base[v] && v != r) {
        vector<int> ds;
        FOR (d, 1, n) if (d != v && !reach(d)[v]) ds.pb(d);
        for (int d : ds) {
          bool ok = 1;
          for (int e : ds) if (e != d && reach(e)[d]) ok = 0;
          if (ok) want = d;
        }
      }
      assert(dt.idom[v] == want);
      assert(!dt.dfn[v] == !base[v]);
    }
    cases++;
  }
  printf("Dominator_Tree: %d graphs (n<=9, multi-edges, self-loops, unreachable vertices) vs brute force\n", cases);
}
