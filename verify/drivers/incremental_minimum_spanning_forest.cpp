#include "../prelude.h"
#include "../../codebook/3_Data_Structure/IncrementalMST.cpp"

// costs must be < INF = 1e9 and W <= 1e9, so pass w - 1;
// self-loops (allowed here) never enter the forest
int main() {
  Waimai;
  int n, m; cin >> n >> m;
  BottleneckTree T(n);
  unordered_map<int, int> id; id.reserve(2 * m);
  FOR (i, 0, m - 1) {
    int u, v, w; cin >> u >> v >> w;
    id[--w] = i;
    int out = u == v ? w : T.add_edge(u, v, w);
    cout << (out == INF ? -1 : id[out]) << " \n"[i == m - 1];
  }
}
