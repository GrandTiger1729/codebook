#include "prelude.h"
#include "stress.h"
const int N = 61;
#include "5_String/Z-value.cpp"
#include "5_String/MainLorentz.cpp"

// every square s[p, p + 2l) must be reported exactly once
int main() {
  int cases = 0; ll total = 0;
  for (int it = 0; it < 20000; it++) {
    int n = rnd(1, it % 10 ? 30 : 120), k = rnd(1, it % 3 ? 2 : 4);
    string s(n, 'a');
    for (char &c : s) c = 'a' + rnd(0, k - 1);
    if (it % 7 == 0) FOR (i, 0, n - 1) s[i] = s[i % max(1, (int)rnd(1, 5))];
    FOR (i, 0, N - 1) rep[i].clear();
    main_lorentz(s, 0, n);
    map<pair<int, int>, int> seen;
    FOR (L, 1, N - 1) for (auto [l, r] : rep[L]) {
      assert(0 <= l && l <= r && r + 2 * L <= n);
      FOR (p, l, r) seen[{L, p}]++;
    }
    int want = 0;
    FOR (L, 1, n / 2) FOR (p, 0, n - 2 * L) {
      bool sq = s.compare(p, L, s, p + L, L) == 0;
      want += sq;
      if (sq != (seen.count({L, p}) > 0) || (sq && seen[{L, p}] != 1))
        printf("s=%s L=%d p=%d want %d got %d\n", s.c_str(), L, p, sq, seen.count({L, p}) ? seen[{L, p}] : 0), fflush(stdout), assert(0);
    }
    assert((int)seen.size() == want);
    total += want, cases++;
  }
  printf("%d strings, n<=120, N=%d, %lld squares each reported once\n", cases, N, total);
}
