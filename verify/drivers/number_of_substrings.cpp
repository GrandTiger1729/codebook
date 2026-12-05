#include "../prelude.h"
const int N = 500005, C = 26;
#include "../../codebook/5_String/exSAM.cpp"

exSAM sam;

int main() {
  Waimai;
  string s; cin >> s;
  sam.insert(s);
  ll ans = 0;
  FOR (v, 2, sam.tot) ans += sam.len[v] - sam.len[sam.link[v]];
  cout << ans << '\n';
}
