#include "../prelude.h"
#include "../../codebook/5_String/ZValue.cpp"

int main() {
  Waimai;
  string s; cin >> s;
  int n = s.size();
  auto z = Zalgo(s);
  z[0] = n;
  for (int i = 0; i < n; i++) cout << z[i] << " \n"[i + 1 == n];
}
