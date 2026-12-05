#include "../prelude.h"
const int N = 20;
#include "../../codebook/2_Graph/ChromaticNumber.cpp"
int main() {
  Waimai;
  int n, m; cin >> n >> m;
  Chromatic g(n);
  FOR (i, 1, m) { int u, v; cin >> u >> v; g.add_edge(u, v); }
  cout << g.solve() << '\n';
}
