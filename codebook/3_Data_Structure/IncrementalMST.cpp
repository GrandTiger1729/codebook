const int INF = 1e9; // all costs < INF
struct BottleneckTree { // 0-base; O(log n) amortized
  vector<int> link, cost;
  BottleneckTree(int n) : link(n, 0), cost(n, INF)
  { link[0] = -1, cost[0] = INF + 1; }
  void rot(int x) {
    int p = link[x], g = link[p];
    swap(cost[x], cost[p]), link[x] = g, link[p] = x;
  }
  void skip(int x) { link[x] = link[link[x]]; }
  void access(int x) {
    for (int p = link[x]; p != -1; p = link[x]) {
      int g = link[p];
      if (cost[x] <= cost[p]) rot(x);
      else if (cost[p] > cost[g]) skip(p), skip(x);
      else if (cost[g] <= cost[x]) rot(p), skip(x);
      else skip(x);
    }
  }
  int query(int x, int y) { // x != y; max edge on the
    access(x), access(y); // MST path, INF if disconnected
    return cost[x];
  }
  int add_edge(int x, int y, int c) { // x != y; returns
    access(x), access(y); // the cost leaving the MST
    if (cost[x] > c) swap(cost[x], c); // (INF: new link)
    return c;
  }
};
