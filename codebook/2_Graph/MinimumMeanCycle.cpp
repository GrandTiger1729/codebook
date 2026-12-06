// 0-base edges {u, v, w}, w of any sign
// returns {p, q}: min mean p/q, gcd = 1; q = 0 if acyclic
// cycle: store the parent edge of each d[k][v], go back n
// steps from the best v; any cycle on that walk is optimal
pair<ll, ll> minMeanCycle(int n,
  vector<tuple<int, int, ll>> &E) { // O(nm) time, O(n^2) mem
  vector d(n + 1, vector<ll>(n, LLONG_MAX));
  d[0].assign(n, 0);
  FOR (k, 1, n) for (auto [u, v, w] : E)
    if (d[k - 1][u] < LLONG_MAX)
      d[k][v] = min(d[k][v], d[k - 1][u] + w);
  ll a = 0, b = 0;
  FOR (v, 0, n - 1) if (d[n][v] < LLONG_MAX) {
    ll x = 0, y = 0; // max over k of (d[n] - d[k]) / (n - k)
    FOR (k, 0, n - 1) if (d[k][v] < LLONG_MAX) {
      ll p = d[n][v] - d[k][v], q = n - k;
      if (!y || p * y > x * q) x = p, y = q;
    }
    if (!b || x * b < a * y) a = x, b = y; // best v
  }
  ll g = b ? gcd(a, b) : 1;
  return {a / g, b / g};
}
