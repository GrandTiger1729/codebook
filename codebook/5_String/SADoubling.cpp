// chars in [1, 127]; O(n log n)
vector<int> suffix_array(string s) {
  s += '\0'; int n = s.size();
  vector<int> sa(n), rnk(s.begin(), s.end()), nrnk(n), lp(n);
  vector<int> cnt(max(n, 256));
  iota(sa.begin(), sa.end(), 0);
  sort(sa.begin(), sa.end(),
    [&](int a, int b) { return s[a] < s[b]; });
  for (int len = 1; len < n; len <<= 1) {
    FOR (i, 0, n - 1) lp[i] = (sa[i] - len + n) % n;
    fill(cnt.begin(), cnt.end(), 0);
    for (int r : rnk) cnt[r]++;
    partial_sum(cnt.begin(), cnt.end(), cnt.begin());
    for (int i = n - 1; i >= 0; i--)
      sa[--cnt[rnk[lp[i]]]] = lp[i];
    nrnk[sa[0]] = 0;
    FOR (i, 1, n - 1) {
      int a = sa[i - 1], b = sa[i];
      nrnk[b] = nrnk[a] + (rnk[a] != rnk[b] ||
        rnk[(a + len) % n] != rnk[(b + len) % n]);
    }
    rnk = nrnk;
  }
  return vector<int>(sa.begin() + 1, sa.end());
}
