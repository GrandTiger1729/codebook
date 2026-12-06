#include "../prelude.h"
const int N = 200005;
vector<int> adj[N];   // DominatorTree reads a global adj, 1-based
#include "../../codebook/2_Graph/Dominator_Tree.cpp"

int main() {
  Waimai;
  int n, m, s; cin >> n >> m >> s;
  while (m--) { int a, b; cin >> a >> b; adj[a + 1].pb(b + 1); }
  DominatorTree dt(n);
  dt.work(s + 1);
  for (int v = 1; v <= n; v++)
    cout << (v == s + 1 ? s : dt.idom[v] - 1) << " \n"[v == n];
}
