// needs dfn[], dep[], LCA(); vs may contain duplicates; ed:
// {parent, child}, children before parents; root ed.back().F
vector<pair<int, int>> virtual_tree(vector<int> vs) {
  sort(vs.begin(), vs.end(),
    [&](int a, int b) { return dfn[a] < dfn[b]; });
  vector<int> st; vector<pair<int, int>> ed;
  auto pop = [&] {
    ed.pb(st[st.size() - 2], st.back()), st.pop_back();
  };
  for (int u : vs) {
    if (st.size()) {
      int p = LCA(st.back(), u);
      while (st.size() > 1 &&
        dep[st[st.size() - 2]] >= dep[p]) pop();
      if (st.back() != p) ed.pb(p, st.back()), st.back() = p;
    }
    if (st.empty() || st.back() != u) st.pb(u);
  }
  while (st.size() > 1) pop();
  return ed;
}
