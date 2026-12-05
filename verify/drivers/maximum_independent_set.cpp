#include "../prelude.h"
const int N = 64;
#include "../../codebook/2_Graph/Maximum_Clique.cpp"
// maximum independent set of G = maximum clique of the complement
int main() {
  Waimai;
  int n, m; cin >> n >> m;
  vector<ll> adj(n, 0);
  FOR (i, 1, m) { int u, v; cin >> u >> v; adj[u] |= 1LL << v, adj[v] |= 1LL << u; }
  MaxClique mc(n);
  FOR (u, 0, n - 1) FOR (v, u + 1, n - 1) if (!(adj[u] >> v & 1)) mc.add_edge(u, v);
  int x = mc.solve();
  cout << x << '\n';
  FOR (i, 0, x - 1) cout << mc.sol[i] << " \n"[i == x - 1];
  if (!x) cout << '\n';
}
