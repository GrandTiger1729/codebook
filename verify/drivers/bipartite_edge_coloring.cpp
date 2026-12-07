#include "../prelude.h"
#include "../../codebook/2_Graph/Vizing_bipartite.cpp"

int main() {
  Waimai;
  int l, r, m; cin >> l >> r >> m;
  vector<pair<int, int>> E(m);
  for (auto &[a, b] : E) cin >> a >> b, b += l;
  auto col = vizing(l + r, E, l);
  cout << ranges::max(col) + 1 << '\n';
  for (int c : col) cout << c << '\n';
}
