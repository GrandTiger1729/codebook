#include "prelude.h"
#include "stress.h"
#include "2_Graph/Planar_Five_Coloring.cpp"
// queue invariant (checked in five_color_inv, made by the .pre.sh): deg[] matches the live
// neighbour lists, and every live vertex that is removable right now is queued (in[v])
vector<int> live_nbrs(int v, const vector<vector<int>> &adj, const vector<bool> &dead) {
  vector<int> r;
  for (int u : adj[v]) if (!dead[u]) r.pb(u);
  return r;
}
long long inv_checks;
void inv_check(int n, const vector<vector<int>> &adj, const vector<int> &deg, const vector<bool> &dead, const vector<bool> &in) {
  inv_checks++;
  FOR (v, 0, n - 1) if (!dead[v]) {
    auto a = live_nbrs(v, adj, dead);
    assert((int)a.size() == deg[v]);
    sort(a.begin(), a.end()), assert(unique(a.begin(), a.end()) == a.end());
    bool removable = deg[v] <= 4;
    if (deg[v] == 5) FOR (i, 0, 4) FOR (j, i + 1, 4) if (deg[a[i]] <= 11 && deg[a[j]] <= 11) {
      auto b = live_nbrs(a[i], adj, dead);
      if (find(b.begin(), b.end(), a[j]) == b.end()) removable = 1;
    }
    if (removable && !in[v]) printf("removable vertex %d (deg %d) not queued\n", v, deg[v]), fflush(stdout), assert(0);
  }
}
#define INVARIANT() inv_check(n, adj, deg, dead, in)
#include "five_color_inv.h"

// 0. queue invariant on small graphs (see inv_check)
// 1. every graph with n <= 6, random dense graphs n <= 9: if a colouring comes
//    back (planar or not) it must be proper; n <= 6 gets stuck only on K6
// 2. random planar graphs (subdivided icosahedra, stacked triangulations,
//    triangulated grids, straight-line graphs on random points incl. hubs of
//    degree >= 12; random edge subsets; shuffled labels): never stuck, proper
typedef vector<array<int, 3>> Faces;
Faces icosphere(int lev, int &n) {
  double ph = (1 + sqrt(5.)) / 2;
  vector<array<double, 3>> P;
  for (int s1 : {-1, 1}) for (int s2 : {-1, 1})
    P.push_back({0, (double)s1, s2 * ph}), P.push_back({(double)s1, s2 * ph, 0}), P.push_back({s2 * ph, 0, (double)s1});
  auto d2 = [&](int a, int b) { double s = 0; FOR (k, 0, 2) s += (P[a][k] - P[b][k]) * (P[a][k] - P[b][k]); return s; };
  n = 12; Faces F;
  FOR (a, 0, 11) FOR (b, a + 1, 11) FOR (c, b + 1, 11)
    if (d2(a, b) < 4.1 && d2(b, c) < 4.1 && d2(a, c) < 4.1) F.push_back({a, b, c});
  FOR (t, 1, lev) {
    map<pair<int, int>, int> mid; Faces G;
    auto M = [&](int a, int b) { auto k = minmax(a, b); auto it = mid.find(k); return it != mid.end() ? it->second : mid[k] = n++; };
    for (auto [a, b, c] : F) {
      int x = M(a, b), y = M(b, c), z = M(c, a);
      G.push_back({a, x, z}), G.push_back({b, y, x}), G.push_back({c, z, y}), G.push_back({x, y, z});
    }
    F = G;
  }
  return F;
}
Faces stacked(int n) { // insert each new vertex into a random face
  Faces F = {{0, 1, 2}, {0, 1, 2}};
  FOR (v, 3, n - 1) {
    int i = rnd(0, F.size() - 1); auto [a, b, c] = F[i];
    F[i] = {a, b, v}, F.push_back({b, c, v}), F.push_back({c, a, v});
  }
  return F;
}
Faces grid(int r, int c, int &n) { // each cell split by a random diagonal
  n = r * c; Faces F;
  FOR (i, 0, r - 2) FOR (j, 0, c - 2) {
    int a = i * c + j, b = a + 1, d = a + c, e = d + 1;
    if (rnd(0, 1)) F.push_back({a, b, e}), F.push_back({a, e, d});
    else F.push_back({a, b, d}), F.push_back({b, e, d});
  }
  return F;
}
vector<vector<int>> build(int n, const Faces &F, int keep) { // keep% of edges
  set<pair<int, int>> E;
  for (auto [a, b, c] : F) for (auto [x, y] : {pair{a, b}, {b, c}, {c, a}}) E.insert(minmax(x, y));
  vector<int> lab(n); iota(lab.begin(), lab.end(), 0); shuffle(lab.begin(), lab.end(), rng);
  vector<vector<int>> g(n);
  for (auto [x, y] : E) if (rnd(1, 100) <= keep) g[lab[x]].push_back(lab[y]), g[lab[y]].push_back(lab[x]);
  for (auto &v : g) shuffle(v.begin(), v.end(), rng);
  return g;
}
typedef array<ll, 2> Pt;
ll cross(Pt o, Pt a, Pt b) { return (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0]); }
bool onseg(Pt a, Pt b, Pt p) { return !cross(a, b, p) && min(a[0], b[0]) <= p[0] && p[0] <= max(a[0], b[0]) && min(a[1], b[1]) <= p[1] && p[1] <= max(a[1], b[1]); }
// straight-line planar graph: random points, add segments in random order unless they cross
vector<vector<int>> segments(int n, int keep) {
  vector<Pt> P(n); int hubs = rnd(0, 3), kind = rnd(0, 2);
  FOR (i, 0, n - 1) {
    if (i < hubs) P[i] = {rnd(-1000, 1000), rnd(-1000, 1000)};
    else if (kind == 0) P[i] = {rnd(-1000000, 1000000), rnd(-1000000, 1000000)};
    else { double t = rndd(0, 2 * acos(-1)), r = kind == 1 ? 1e6 : rndd(1e3, 1e6); P[i] = {(ll)(r * cos(t)), (ll)(r * sin(t))}; }
  }
  vector<pair<int, int>> C, E;
  FOR (i, 0, n - 1) FOR (j, i + 1, n - 1) C.pb(i, j);
  shuffle(C.begin(), C.end(), rng);
  for (auto [a, b] : C) {
    bool ok = P[a] != P[b];
    FOR (k, 0, n - 1) if (ok && k != a && k != b && onseg(P[a], P[b], P[k])) ok = 0;
    for (auto [c, d] : E) if (ok && a != c && a != d && b != c && b != d) {
      ll d1 = cross(P[a], P[b], P[c]), d2 = cross(P[a], P[b], P[d]), d3 = cross(P[c], P[d], P[a]), d4 = cross(P[c], P[d], P[b]);
      if ((d1 > 0) != (d2 > 0) && (d3 > 0) != (d4 > 0)) ok = 0;
    }
    if (ok) E.pb(a, b);
  }
  vector<int> lab(n); iota(lab.begin(), lab.end(), 0); shuffle(lab.begin(), lab.end(), rng);
  vector<vector<int>> g(n);
  for (auto [x, y] : E) if (rnd(1, 100) <= keep) g[lab[x]].pb(lab[y]), g[lab[y]].pb(lab[x]);
  return g;
}
void check(int n, const vector<vector<int>> &g, const vector<int> &col) {
  assert((int)col.size() == n);
  FOR (v, 0, n - 1) {
    assert(0 <= col[v] && col[v] < 5);
    for (int u : g[v]) assert(col[u] != col[v]);
  }
}
int main() {
  long long small = 0, stuck = 0;
  FOR (n, 1, 6) FOR (msk, 0, (1 << n * (n - 1) / 2) - 1) {
    vector<vector<int>> g(n); int b = 0;
    FOR (i, 0, n - 1) FOR (j, i + 1, n - 1) if (msk >> b++ & 1) g[i].pb(j), g[j].pb(i);
    auto col = five_color(n, g), col2 = five_color_inv(n, g); small++;
    assert(col == col2);
    bool k6 = n == 6 && msk == (1 << 15) - 1;
    assert(col.empty() == k6);
    if (!k6) check(n, g, col);
  }
  FOR (it, 1, 200000) {
    int n = rnd(7, 9), p = rnd(30, 100); vector<vector<int>> g(n);
    FOR (i, 0, n - 1) FOR (j, i + 1, n - 1) if (rnd(1, 100) <= p) g[i].pb(j), g[j].pb(i);
    auto col = five_color(n, g); small++;
    if (col.empty()) stuck++; else check(n, g, col);
  }
  int seg = 0;
  FOR (it, 1, 6000) {
    int n = rnd(1, 45); auto g = segments(n, it % 4 ? 100 : rnd(50, 99));
    check(n, g, five_color(n, g)), seg++;
    if (it % 3 == 0) five_color_inv(n, g);
  }
  FOR (it, 1, 20000) { // dense, mostly non-planar: the invariant does not need planarity
    int n = rnd(7, 16), p = rnd(20, 70); vector<vector<int>> g(n);
    FOR (i, 0, n - 1) FOR (j, i + 1, n - 1) if (rnd(1, 100) <= p) g[i].pb(j), g[j].pb(i);
    five_color_inv(n, g);
  }
  for (int n : {6, 7}) {
    vector<vector<int>> g(n);
    FOR (i, 0, n - 1) FOR (j, 0, n - 1) if (i != j) g[i].push_back(j);
    assert(five_color(n, g).empty());
  }
  int cases = 0;
  FOR (it, 0, 3999) {
    int n, kind = it % 3, keep = it % 4 ? 100 : rnd(50, 99); Faces F;
    if (kind == 0) F = icosphere(rnd(0, 3), n);
    else if (kind == 1) n = rnd(3, 300), F = stacked(n);
    else F = grid(rnd(2, 21), rnd(2, 21), n);
    auto g = build(n, F, keep);
    check(n, g, five_color(n, g)), cases++;
  }
  printf("%lld small graphs (%lld non-planar stuck), %d triangulation-based + %d straight-line planar; invariant checked %lld times\n", small, stuck, cases, seg, inv_checks);
}
