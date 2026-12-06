struct exSAM { // root = 1, link[root] = 0
  // v holds the substrings of length (len[link[v]], len[v]]
  int next[N * 2][C], link[N * 2], len[N * 2], tot;
  int cnt[N * 2]; // occurrences, after count()
  int ord[N * 2]; // sorted by len, after count()
  void reset() { tot = 0, newnode(0); }
  exSAM() { reset(); }
  int newnode(int l) {
    fill_n(next[++tot], C, 0);
    len[tot] = l, link[tot] = cnt[tot] = 0;
    return tot;
  }
  int split(int p, int c) {
    int q = next[p][c];
    if (len[q] == len[p] + 1) return q;
    int clone = newnode(len[p] + 1);
    copy_n(next[q], C, next[clone]);
    link[clone] = link[q], link[q] = clone;
    for (; p && next[p][c] == q; p = link[p])
      next[p][c] = clone;
    return clone;
  }
  // trie input: in BFS order, sam[v] = extend(sam[par], c)
  int extend(int p, int c) {
    if (next[p][c]) return split(p, c);
    int cur = newnode(len[p] + 1);
    for (; p && !next[p][c]; p = link[p]) next[p][c] = cur;
    link[cur] = p ? split(p, c) : 1;
    return cur;
  }
  void insert(const string &s) {
    int last = 1;
    for (char c : s) ++cnt[last = extend(last, c - 'a')];
  }
  void count() {
    vector<int> b(tot + 1);
    FOR (i, 1, tot) ++b[len[i]];
    partial_sum(b.begin(), b.end(), b.begin());
    FOR (i, 1, tot) ord[--b[len[i]]] = i;
    for (int i = tot - 1; i; i--)
      cnt[link[ord[i]]] += cnt[ord[i]];
  }
  // longest substr of t that occurs in some inserted string
  int lcs(const string &t) {
    int v = 1, l = 0, ans = 0;
    for (char ch : t) {
      int c = ch - 'a';
      while (v > 1 && !next[v][c]) v = link[v], l = len[v];
      if (next[v][c]) v = next[v][c], l++;
      ans = max(ans, l);
    }
    return ans;
  }
};
