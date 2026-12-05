#include "prelude.h"
#include "stress.h"
#include "5_String/Manacher.cpp"

// z[c + 1] - 1 (centre c / 2) vs brute force; the alphabet includes the padding '%'
int main() {
  int cases = 0;
  for (int it = 0; it < 20000; it++) {
    int n = rnd(0, it % 10 ? 20 : 200), k = rnd(1, 3);
    string s(n, 'a');
    for (char &c : s) c = "a%b"[rnd(0, k - 1)];
    auto z = Manacher(s);
    assert((int)z.size() == 2 * n + 1);
    FOR (c, 0, 2 * n - 2) {
      int l = c / 2, r = (c + 1) / 2, want = 0; // s[l] .. s[r] mirror
      while (l >= 0 && r < n && s[l] == s[r]) want = r - l + 1, l--, r++;
      if (z[c + 1] - 1 != want) printf("s=%s c=%d want %d got %d\n", s.c_str(), c, want, z[c + 1] - 1), fflush(stdout), assert(0);
    }
    cases++;
  }
  printf("%d strings, n<=200, alphabet includes '%%'\n", cases);
}
