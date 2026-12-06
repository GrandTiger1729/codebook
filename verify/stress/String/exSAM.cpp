#include "prelude.h"
// exSAM vs brute force on several strings: for every distinct substring t,
// cnt of its state = occurrences of t over all strings; states are nonempty
// (len[v] > len[link[v]]), so the distinct count is sum len[v] - len[link[v]].
// lcs(t) vs brute force over the substrings of t.
// Also trie input: extend(sam[par], c) in BFS order must give the same SAM.
#include "stress.h"
const int N = 200, C = 3;
#include "5_String/exSAM.cpp"
exSAM x, y;
int main() {
  ll checked = 0;
  FOR (it, 1, 20000) {
    int k = rnd(1, 4), A = rnd(1, 3); vector<string> v;
    FOR (i, 1, k) {
      string s; int L = rnd(1, 8);
      FOR (j, 1, L) s += char('a' + rnd(0, A - 1));
      v.pb(s);
    }
    map<string, int> occ;
    for (auto &s : v) FOR (i, 0, (int)s.size() - 1) FOR (j, i, (int)s.size() - 1)
      occ[s.substr(i, j - i + 1)]++;
    x.reset(); for (auto &s : v) x.insert(s); x.count();
    ll d = 0;
    FOR (i, 2, x.tot) { assert(x.len[i] > x.len[x.link[i]]); d += x.len[i] - x.len[x.link[i]]; }
    assert(d == (ll)occ.size());
    FOR (i, 1, x.tot - 1) assert(x.len[x.ord[i - 1]] <= x.len[x.ord[i]]);
    // trie of v, then extend in BFS order; cnt added by hand
    vector<array<int, C>> tr(1); vector<int> tc(1);
    for (auto &s : v) {
      int u = 0;
      for (char ch : s) {
        int c = ch - 'a';
        if (!tr[u][c]) tr[u][c] = tr.size(), tr.pb(), tc.pb(0);
        tc[u = tr[u][c]]++;
      }
    }
    y.reset(); vector<int> sam(tr.size()); sam[0] = 1;
    queue<int> q; q.push(0);
    while (!q.empty()) {
      int u = q.front(); q.pop();
      FOR (c, 0, C - 1) if (int w = tr[u][c]) {
        y.cnt[sam[w] = y.extend(sam[u], c)] += tc[w];
        q.push(w);
      }
    }
    y.count(); assert(y.tot == x.tot);
    // lcs(t) vs the longest substring of t in occ
    FOR (rep, 1, 3) {
      string t; int L = rnd(0, 10);
      FOR (j, 1, L) t += char('a' + rnd(0, C - 1));
      int want = 0;
      FOR (i, 0, L - 1) FOR (j, i, L - 1)
        if (occ.count(t.substr(i, j - i + 1))) want = max(want, j - i + 1);
      assert(x.lcs(t) == want);
    }
    for (auto &[t, c] : occ) {
      int p = 1, r = 1;
      for (char ch : t) p = x.next[p][ch - 'a'], r = y.next[r][ch - 'a'];
      assert(p && x.cnt[p] == c && r && y.cnt[r] == c);
      checked++;
    }
  }
  printf("%lld substrings ok\n", checked);
}
