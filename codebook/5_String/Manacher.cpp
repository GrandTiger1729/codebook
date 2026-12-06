// t = %s[0]%s[1]%...%; z[i] - 1 = length of the longest
// palindrome centred at t[i] (s[j]: i = 2j + 1, between
// s[j], s[j + 1]: i = 2j + 2)
vector<int> Manacher(const string &s) {
  string t = "%";
  for (char c : s) t += c, t += '%';
  int n = t.size(); vector<int> z(n);
  for (int i = 0, l = 0, r = 0; i < n; i++) {
    z[i] = i < r ? min(z[2 * l - i], r - i) : 1;
    while (i - z[i] >= 0 && i + z[i] < n &&
      t[i - z[i]] == t[i + z[i]]) z[i]++;
    if (i + z[i] > r) l = i, r = i + z[i];
  }
  return z;
}
