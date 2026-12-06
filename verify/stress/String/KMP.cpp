#include "prelude.h"
#include "stress.h"
#include "5_String/KMP.cpp"

int main() {
  int cases = 0;
  for (int it = 0; it < 200000; it++) {
    int sig = rnd(1, 3), n = rnd(0, 30), m = rnd(1, 8);
    if (it % 10 == 0) m = rnd(1, 40);
    string A, B;
    FOR (i, 1, n) A += char('a' + rnd(0, sig - 1));
    FOR (i, 1, m) B += char('a' + rnd(0, sig - 1));
    vector<int> want;
    for (int i = 0; i + m <= n; i++) if (A.compare(i, m, B) == 0) want.pb(i);
    assert(match(A, B) == want);
    auto f = kmp(A); // border array vs brute force
    assert(f.size() == A.size());
    FOR (i, 0, n - 1) {
      int b = 0;
      FOR (l, 1, i) if (A.compare(0, l, A, i + 1 - l, l) == 0) b = l;
      assert(f[i] == b);
    }
    vector<int> a(A.begin(), A.end()), b(B.begin(), B.end());
    assert(match(a, b) == want && kmp(a) == f); // vector<int> too
    cases++;
  }
  printf("KMP ok: %d random cases (sigma<=3, |A|<=30, |B|<=40; match and border array; string and vector<int>)\n", cases);
}
