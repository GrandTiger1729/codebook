struct Chromatic { // 0-base, n <= N, O(n 2^n)
  int n, E[N];
  const ll MOD = 1e9 + 7;
  inline static int ind[1 << N], cnt[(1 << N) + 1];
  // ind[msk] = #(independent sets) in msk (incl. empty)
  // chi <= k iff sum_msk (-1)^|msk| ind[msk]^k != 0
  Chromatic(int n) : n(n), E{} {}
  void add_edge(int u, int v)
  { E[u] |= 1 << v, E[v] |= 1 << u; }
  int solve() {
    ind[0] = 1;
    FOR (msk, 1, (1 << n) - 1) { // v: lowest vertex of msk
      int v = __builtin_ctz(msk), R = msk ^ 1 << v;
      ind[msk] = ind[R] + ind[R & ~E[v]];
    }
    FOR (msk, 0, (1 << n) - 1) // group msk by ind[msk]
      cnt[ind[msk]] += __builtin_parity(msk) ? -1 : 1;
    vector<pair<ll, ll>> h; // {ind[msk], cnt[ind[msk]]}
    FOR (x, 1, 1 << n) if (cnt[x])
      h.pb(x, cnt[x]), cnt[x] = 0;
    FOR (k, 1, n - 1) {
      ll sum = 0; // update c in place
      for (auto &[x, c] : h) c = c * x % MOD, sum += c;
      if (sum % MOD) return k;
    }
    return n;
  }
};
