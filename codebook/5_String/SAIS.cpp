// s[i] in [0, K), no sentinel needed
// returns sa of size n; O(n + K)
vector<int> sais(vector<int> s, int K) {
  int n = s.size(), last = n, m = 0, nl = 0;
  if (n <= 1) return vector<int>(n);
  vector<int> cnt(2 * K + 1), id(n), pos{n - 1}, nsa;
  s.pb(-1);
  for (int i = n; i--;) {
    s[i] = 2 * s[i] + (2 * s[i] < s[i + 1]);
    cnt[s[i] + 1]++;
    if (s[i] % 2 < s[i + 1] % 2)
      id[i + 1] = ++nl, pos.pb(i + 1);
  }
  partial_sum(cnt.begin(), cnt.end(), cnt.begin());
  for (;;) {
    vector<int> sa(n), head = cnt, tail = cnt;
    for (int x : m ? nsa : pos) sa[head[s[x]]++] = x;
    for (int ty : {0, 1}) FOR (i, 0, n - 1) {
      int x = sa[ty ? n - 1 - i : i] - 1;
      if (x >= 0 && (s[x] & 1) == ty)
        sa[ty ? --tail[s[x] + 1] : head[s[x]]++] = x;
    }
    if (m || !nl) return sa;
    vector<int> ns(nl + 1);
    for (int x : sa) if (id[x]) {
      int i = x, j = exchange(last, x);
      while (s[i] == s[j] && (i == x || !id[i])) i++, j++;
      ns[nl - id[x]] = m += (s[i] != s[j]);
    }
    for (int i : sais(ns, m + 1)) nsa.pb(pos[nl - i]);
  }
}
