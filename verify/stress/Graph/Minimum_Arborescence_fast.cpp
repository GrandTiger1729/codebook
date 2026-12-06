// Minimum_Arborescence_fast.cpp vs
// 1. brute force (every choice of one in-edge per non-root vertex) on small random
//    multigraphs, including ones with no arborescence and n = 1;
// 2. O(nm) Chu-Liu/Edmonds on medium multigraphs (n <= 40, many parallel edges and
//    repeated weights), where contractions nest and roots carry pending adds.
// Checks: an answer exists iff the result has n - 1 edges, and then the edges form
// an arborescence rooted at root with the reference minimum weight.
#include "prelude.h"
#include "stress.h"
#include "3_Data_Structure/DSU.cpp"
#include "2_Graph/Minimum_Arborescence_fast.cpp"
const ll NONE = LLONG_MAX;
ll brute(int n, int root, const vector<E> &e) {
  int m = e.size();
  vector<vector<int>> in(n);
  FOR (i, 0, m - 1) if (e[i].s != e[i].t && e[i].t != root) in[e[i].t].pb(i);
  ll best = NONE;
  vector<int> pick(n, -1);
  function<void(int, ll)> go = [&](int v, ll w) {
    if (v == n) {
      FOR (u, 0, n - 1) { // every vertex reaches root
        int x = u, steps = 0;
        while (x != root && steps <= n) x = e[pick[x]].s, steps++;
        if (x != root) return;
      }
      best = min(best, w);
      return;
    }
    if (v == root) return go(v + 1, w);
    for (int i : in[v]) pick[v] = i, go(v + 1, w + e[i].w);
  };
  go(0, 0);
  return best;
}
ll chu_liu(int n, int root, vector<E> es) { // O(nm), weight only
  ll res = 0;
  while (true) {
    vector<ll> in(n, NONE); vector<int> pre(n, -1);
    for (auto &x : es) if (x.s != x.t && x.w < in[x.t]) in[x.t] = x.w, pre[x.t] = x.s;
    FOR (v, 0, n - 1) if (v != root && in[v] == NONE) return NONE;
    int cnt = 0; vector<int> id(n, -1), vis(n, -1);
    in[root] = 0;
    FOR (v, 0, n - 1) {
      res += in[v];
      int x = v;
      while (vis[x] != v && id[x] == -1 && x != root) vis[x] = v, x = pre[x];
      if (x != root && id[x] == -1) {
        for (int y = pre[x]; y != x; y = pre[y]) id[y] = cnt;
        id[x] = cnt++;
      }
    }
    if (cnt == 0) return res;
    FOR (v, 0, n - 1) if (id[v] == -1) id[v] = cnt++;
    for (auto &x : es) {
      int t = x.t;
      x.s = id[x.s], x.t = id[x.t];
      if (x.s != x.t) x.w -= in[t];
    }
    n = cnt, root = id[root];
  }
}
void check(int n, int root, const vector<E> &e, ll best) {
  int m = e.size();
  auto ans = directedMST(e, n, root);
  if (best == NONE) { assert((int)ans.size() != n - 1); return; } // no answer: detectable by size
  assert((int)ans.size() == n - 1);
  vector<int> par(n, -1), seen(m);
  ll w = 0;
  for (int i : ans) {
    assert(0 <= i && i < m && !seen[i]++);
    assert(e[i].t != root && par[e[i].t] == -1 && e[i].s != e[i].t);
    par[e[i].t] = e[i].s, w += e[i].w;
  }
  FOR (u, 0, n - 1) {
    int x = u, steps = 0;
    while (x != root && steps <= n) x = par[x], steps++;
    assert(x == root);
  }
  assert(w == best);
}
int main() {
  int cases = 0, none = 0, ones = 0;
  FOR (it, 1, 30000) {
    int n = rnd(1, 6), root = rnd(0, n - 1), m = rnd(0, 12);
    vector<E> e;
    FOR (i, 1, m) e.pb(E{(int)rnd(0, n - 1), (int)rnd(0, n - 1), rnd(-5, 20)});
    ll best = brute(n, root, e);
    assert(best == chu_liu(n, root, e)); // the reference agrees with brute force
    check(n, root, e, best);
    none += best == NONE, ones += n == 1, cases++;
  }
  int medium = 0;
  FOR (it, 1, 20000) {
    int n = rnd(2, 40), root = rnd(0, n - 1), m = rnd(n, 6 * n), W = rnd(1, 10);
    vector<E> e;
    if (rnd(0, 3)) FOR (v, 0, n - 1) if (v != root) e.pb(E{(int)rnd(0, n - 1), v, rnd(0, 3 * W)}); // usually solvable
    while ((int)e.size() < m) e.pb(E{(int)rnd(0, n - 1), (int)rnd(0, n - 1), rnd(-W, W)});
    shuffle(e.begin(), e.end(), rng);
    check(n, root, e, chu_liu(n, root, e)), medium++;
  }
  printf("Arborescence ok: %d small graphs vs brute force (%d with no answer, %d with n = 1), %d medium vs Chu-Liu/Edmonds\n", cases, none, ones, medium);
}
