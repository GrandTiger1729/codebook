// fail[i]: border of s[0..i], its period is i + 1 - fail[i]
vector<int> kmp(const auto &s) {
  vector<int> fail(s.size());
  for (int i = 1, k = 0; i < (int)s.size(); i++) {
    while (k > 0 && s[i] != s[k]) k = fail[k - 1];
    fail[i] = (k += (s[i] == s[k]));
  }
  return fail;
}
vector<int> match(const auto &A, const auto &B) {
  vector<int> fail = kmp(B), ans;
  for (int i = 0, k = 0; i < (int)A.size(); i++) {
    while (k > 0 && A[i] != B[k]) k = fail[k - 1];
    k += (A[i] == B[k]);
    if (k == (int)B.size())
      ans.pb(i + 1 - k), k = fail[k - 1];
  }
  return ans; // starts of B in A; B non-empty
}
