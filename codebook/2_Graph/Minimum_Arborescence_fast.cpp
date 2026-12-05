// needs DSU (Union(x, y) makes x the root)
// 0-base; O(E log E)
struct Leftist { // node i has key t[i].w; a heap is its root
  struct Node { ll w, lz = 0; int l = -1, r = -1, d = 1; };
  vector<Node> t; // lz: pending add for the children
  Leftist(int m) : t(m) {}
  void add(int x, ll v)
  { if (x >= 0) t[x].w += v, t[x].lz += v; }
  int merge(int a, int b) { // -1: empty
    if (a < 0 || b < 0) return max(a, b);
    if (t[b].w < t[a].w) swap(a, b);
    auto &[w, lz, l, r, d] = t[a];
    add(l, lz), add(r, lz), lz = 0;
    r = merge(r, b);
    if (l < 0 || t[l].d < t[r].d) swap(l, r);
    d = r < 0 ? 1 : t[r].d + 1;
    return a;
  }
  int pop(int x) { // returns the new root
    add(t[x].l, t[x].lz), add(t[x].r, t[x].lz);
    return merge(t[x].l, t[x].r);
  }
};
struct E { int s, t; ll w; };
vector<int> directedMST(
  const vector<E> &e, int n, int root) {
  int m = e.size();
  Leftist hp(m); // heap node i = edge i
  vector<int> h(n * 2, -1);
  FOR (i, 0, m - 1)
    hp.t[i].w = e[i].w, h[e[i].t] = hp.merge(h[e[i].t], i);
  DSU dsu(n * 2);
  vector<int> v(n * 2, -1), pa(n * 2, -1), in(n * 2);
  auto src = [&](int i) { return dsu.boss(e[i].s); };
  int pc = v[root] = n;
  FOR (i, 0, n - 1) if (v[i] == -1)
    for (int p = i; v[p] < 0 || v[p] == i; p = src(in[p])) {
      if (v[p] == i) // cycle: contract it into new node q
        for (int q = pc++; p != q; p = src(in[p]))
          hp.add(h[p], -hp.t[h[p]].w), pa[p] = q,
          dsu.Union(q, p), h[q] = hp.merge(h[q], h[p]);
      while (h[p] >= 0 && src(h[p]) == p)
        h[p] = hp.pop(h[p]);
      if (h[p] < 0) return {};
      v[p] = i, in[p] = h[p];
    }
  vector<int> ans;
  for (int i = pc - 1; i >= 0; i--) if (v[i] != n) {
    for (int f = e[in[i]].t; f >= 0 && v[f] != n; f = pa[f])
      v[f] = n;
    ans.pb(in[i]);
  }
  return ans; // edge ids; answer exists iff size() == n - 1
}
