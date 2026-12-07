// edges (a, b), 0 <= a < L, 0 <= b < R, multi-edges ok;
// returns the colour of each edge in [0, Delta)
vector<int> bipartiteEdgeColoring(int L, int R,
  const vector<pair<int, int>> &E) {
  int m = E.size(), n = 0;
  vector<int> g(L + R), col(m); // g: vertex -> group
  for (auto [a, b] : E) g[a]++, g[L + b]++;
  int k = ranges::max(g);
  for (int i = 0, s = 0; i < L + R; i++) { // degree sum of
    if (!i || i == L || s + g[i] > k) n++, s = 0; // group
    s += g[i], g[i] = n - 1; // <= k, so n <= 4m / k + 2
  }
  auto other = [&](int e, int v) {
    return g[E[e].F] ^ g[L + E[e].S] ^ v; };
  vector adj(n, vector<int>(k, -1)); // adj[v][c]: edge id
  vector<int> ord(m); // random order and random free
  iota(ord.begin(), ord.end(), 0); // colours: provable
  mt19937 rng(random_device{}()); // time bound
  ranges::shuffle(ord, rng);
  for (int e : ord) {
    int u = g[E[e].F], v = other(e, u), c, d, x = u;
    do c = rng() % k; while (adj[u][c] >= 0);
    for (d = c; adj[v][d] >= 0; ) d = rng() % k;
    for (int t = d; x >= 0; t ^= c ^ d) { // flip d/c path
      int f = adj[x][t]; // from u, so d is free at u
      swap(adj[x][c], adj[x][d]);
      x = f < 0 ? -1 : other(f, x);
    }
    adj[u][d] = adj[v][d] = e;
  }
  FOR (v, 0, n - 1) FOR (c, 0, k - 1)
    if (adj[v][c] >= 0) col[adj[v][c]] = c;
  return col;
} // O(m sqrt m) expected, O(m log m) measured; O(m) memory
