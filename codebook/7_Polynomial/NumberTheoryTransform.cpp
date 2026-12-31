#define SZ(a) ((int)a.size())
#define ALL(v) v.begin(), v.end()
// needs MOD, G (primitive root), N = 2^t, add/sub/mul/Pow
struct NTT {
  int w[N]; // k = 2^u: w[k..2k) = powers of a 2k-th root
  NTT() {
    for (int k = 1; k < N; k <<= 1) {
      int z = Pow(G, (MOD - 1) / (2 * k)); w[k] = 1;
      FOR (j, k + 1, 2 * k - 1) w[j] = mul(w[j - 1], z);
    }
  } // 0 <= a[i] < MOD
  void operator()(vector<int>& a, bool inv = false) {
    int n = SZ(a);
    for (int j = 1, x = 0; j < n - 1; j++) {
      for (int k = n >> 1; (x ^= k) < k; k >>= 1) {}
      if (j < x) swap(a[x], a[j]);
    }
    for (int k = 1; k < n; k <<= 1)
      for (int i = 0; i < n; i += 2 * k)
        FOR (j, i, i + k - 1) {
          int tmp = mul(a[j + k], w[k + j - i]);
          a[j + k] = sub(a[j], tmp), a[j] = add(a[j], tmp);
        }
    if (!inv) return;
    reverse(a.begin() + 1, a.end());
    int invn = Pow(n, MOD - 2);
    FOR (i, 0, n - 1) a[i] = mul(a[i], invn);
  }
} ntt;