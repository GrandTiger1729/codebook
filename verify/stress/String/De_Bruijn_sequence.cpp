#include "prelude.h"
#include "stress.h"
#include "5_String/De_Bruijn_sequence.cpp"

// de_bruijn(c, n, k): length n + k - 1 over [0, c) whose k length-n windows are pairwise
// distinct (k <= c^n); for k = c^n, the first c^n symbols are a cyclic de Bruijn sequence.
vector<int> out;
int main() {
  int cases = 0;
  for (int C = 1; C <= 10; C++)
    for (int N = 1; N <= 20; N++) {
      ll tot = 1; bool big = false;
      FOR (i, 1, N) { tot *= C; if (tot > 60000) { big = true; break; } }
      if (big) continue;
      vector<ll> Ks = {tot, 1, tot / 2 + 1, rnd(1, tot), rnd(1, tot)};
      for (ll K : Ks) {
        out = de_bruijn(C, N, K);
        int L = N + K - 1;
        assert((int)out.size() == L);
        FOR (i, 0, L - 1) assert(0 <= out[i] && out[i] < C);
        vector<char> seen(tot, 0);
        for (int i = 0; i + N <= L; i++) {
          ll code = 0; FOR (k, 0, N - 1) code = code * C + out[i + k];
          assert(!seen[code]); seen[code] = 1;
        }
        if (K == tot) {                               // cyclic check on first C^N symbols
          vector<char> seen2(tot, 0);
          FOR (i, 0, tot - 1) {
            ll code = 0; FOR (k, 0, N - 1) code = code * C + out[(i + k) % tot];
            assert(!seen2[code]); seen2[code] = 1;
          }
        }
        cases++;
      }
    }
  // full sequence, C=10, N=5 -> 10^5 + 4 symbols
  { int C = 10, N = 5, K = 100000; out = de_bruijn(C, N, K);
    vector<char> seen(K, 0);
    for (int i = 0; i < K; i++) { int code = 0; FOR (k, 0, N - 1) code = code * C + out[i + k]; assert(!seen[code]); seen[code] = 1; }
    cases++; }
  // large n, few windows: deep recursion, output still exactly n + k - 1
  for (int C : {1, 2, 26}) for (int K : {1, 2, 5}) {
    int N = 3000; if (C == 1 && K > 1) continue;
    out = de_bruijn(C, N, K);
    assert((int)out.size() == N + K - 1);
    set<vector<int>> w;
    FOR (i, 0, K - 1) w.insert(vector<int>(out.begin() + i, out.begin() + i + N));
    assert((int)w.size() == K);
    cases++;
  }
  printf("De_Bruijn ok: %d (C,N,K) cases, C<=10, C^N<=6e4 plus C=10,N=5 full, N=3000 small K\n", cases);
}
