#include "prelude.h"
#include "stress.h"
#include "5_String/SA_Doubling.cpp"

vector<int> brute(const string &s) {
  int n = s.size(); vector<int> sa(n); iota(sa.begin(), sa.end(), 0);
  sort(sa.begin(), sa.end(), [&](int a, int b) { return s.compare(a, string::npos, s, b, string::npos) < 0; });
  return sa;
}
int main() {
  int cases = 0;
  assert(suffix_array(string()).empty());
  for (int sig = 1; sig <= 3; sig++)            // exhaustive small
    for (int n = 1; n <= (sig == 1 ? 30 : sig == 2 ? 13 : 8); n++) {
      int tot = 1; FOR (i, 1, n) tot *= sig;
      for (int mask = 0; mask < tot; mask++) {
        string s; int x = mask;
        FOR (i, 1, n) s += char('a' + x % sig), x /= sig;
        assert(suffix_array(s) == brute(s)); cases++;
      }
    }
  for (int it = 0; it < 4000; it++) {            // random, periodic, full byte range 1..127
    int sig = it % 5 == 0 ? 127 : rnd(1, 4), n = rnd(1, it % 200 == 0 ? 3000 : 200);
    string s(n, 'a');
    for (auto &c : s) c = sig == 127 ? char(rnd(1, 127)) : char('a' + rnd(0, sig - 1));
    if (it % 4 == 0) { int p = rnd(1, n); FOR (i, p, n - 1) s[i] = s[i - p]; }
    assert(suffix_array(s) == brute(s)); cases++;
  }
  printf("SA_Doubling ok: %d cases (exhaustive sigma<=3, random n<=3000 incl. periodic, chars 1..127)\n", cases);
}
