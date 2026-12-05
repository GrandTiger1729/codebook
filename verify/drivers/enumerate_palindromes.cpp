#include "../prelude.h"
#include "../../codebook/5_String/Manacher.cpp"

int main() {
  Waimai;
  string s; cin >> s;
  int n = s.size();
  auto z = Manacher(s); // LC centre c is padded index c + 1
  FOR (c, 0, 2 * n - 2) cout << z[c + 1] - 1 << " \n"[c == 2 * n - 2];
}
