#include "prelude.h"
#include "stress.h"
#include "9_Else/MatroidIntersection.cpp"
// Graphic matroid (edges of a random multigraph with self-loops, n <= 7)
// intersected with a partition matroid (colour c, at most cap[c] edges),
// m <= 12 edges. Weights are all 0, small (many ties) or in [-1e6, 1e6].
// For every size k up to the maximum (and the default k), the result must
// be a forest respecting every colour cap, of size min(k, max), whose
// weight equals the 2^m brute-force best of that size.
int main() {
  int cases = 0, checks = 0;
  FOR (it, 1, 4000) {
    int n = rnd(1, 5) == 1 ? rnd(1, 2) : rnd(3, 7), m = rnd(0, 3) ? rnd(4, 12) : rnd(0, 3), K = rnd(1, 4);
    int mode = rnd(0, 2);
    vector<pair<int, int>> e(m);
    vector<int> col(m), cap(K);
    vector<ll> w(m);
    for (auto &[a, b] : e) {                   // ~1/10 self-loops
      a = rnd(0, n - 1), b = rnd(0, n - 1);
      while (n > 1 && a == b && rnd(1, 10) > 1) b = rnd(0, n - 1);
    }
    for (int &c : col) c = rnd(0, K - 1);
    for (int &c : cap) c = rnd(1, 8) == 1 ? 0 : rnd(1, 4);
    for (ll &x : w) x = mode == 0 ? 0 : mode == 1 ? rnd(0, 3) : rnd(-1000000, 1000000);
    auto ok = [&](const vector<int> &s) {
      vector<int> f(n), cnt(K, 0);
      iota(f.begin(), f.end(), 0);
      function<int(int)> fd = [&](int a) { return f[a] == a ? a : f[a] = fd(f[a]); };
      FOR (i, 0, m - 1) if (s[i]) {
        if (++cnt[col[i]] > cap[col[i]]) return false;
        int a = fd(e[i].F), b = fd(e[i].S);
        if (a == b) return false;
        f[a] = b;
      }
      return true;
    };
    vector<ll> best(m + 1, LLONG_MIN);         // best weight of each size
    FOR (msk, 0, (1 << m) - 1) {
      vector<int> s(m);
      ll sw = 0;
      FOR (i, 0, m - 1) s[i] = msk >> i & 1, sw += s[i] ? w[i] : 0;
      int pc = __builtin_popcount(msk);
      if (sw > best[pc] && ok(s)) best[pc] = sw;
    }
    int rmax = 0;
    FOR (s, 0, m) if (best[s] != LLONG_MIN) rmax = s;
    FOR (k, 0, rmax + 1) {                      // k = rmax + 1: default k
      GraphMat g(n, e);
      ColorMat c(col, cap);
      vector<int> sel = k > rmax ? matroid_isect(m, g, c, w) : matroid_isect(m, g, c, w, k);
      assert((int)sel.size() == m);
      int got = 0;
      ll sw = 0;
      FOR (i, 0, m - 1) assert(sel[i] == 0 || sel[i] == 1), got += sel[i], sw += sel[i] ? w[i] : 0;
      assert(ok(sel));
      assert(got == min(k, rmax));
      assert(sw == best[got]);
      checks++;
    }
    cases++;
  }
  printf("MatroidIntersection: %d instances x every size k (graphic x colour, n<=7, m<=12, weights 0 / small / +-1e6) = %d checks vs 2^m brute force\n",
    cases, checks);
}
