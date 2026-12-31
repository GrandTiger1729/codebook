// (n! without factor p) % p^k, pk = p^k
ll fac_no_p(ll n, ll p, ll pk) {
  vector<ll> prod(pk + 1, 1);
  FOR (i, 1, pk)
    prod[i] = prod[i - 1] * (i % p ? i : 1) % pk;
  ll rt = 1;
  for (; n; n /= p) {
    if (n / pk % 2) rt = rt * prod[pk] % pk;
    rt = rt * prod[n % pk] % pk;
  }
  return rt;
} // O(p^k + log_p n)
