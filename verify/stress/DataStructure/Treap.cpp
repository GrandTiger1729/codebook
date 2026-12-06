#include "prelude.h"
#include "stress.h"
vector<int> got;
void inorder(struct node *o);
#define OPERATE(b) (got.clear(), inorder(b))
#include "treap_hooked.h"
void inorder(node *o) { if (o) inorder(o->l), got.pb(o->data), inorder(o->r); }
vector<int> all(node *o) { got.clear(); inorder(o); return got; }
void destroy(node *o) { if (o) destroy(o->l), destroy(o->r), delete o; }

int main() {
  long ops = 0, intervals = 0;
  for (int it = 0; it < 3000; it++) {
    node *o = 0; vector<int> ref;   // sorted multiset
    int V = rnd(1, it % 2 ? 10 : 1000), Q = rnd(1, 300);
    while (Q--) {
      int t = rnd(0, 5), x = rnd(0, V);
      if (t <= 1) { insert(o, x); ref.insert(upper_bound(ref.begin(), ref.end(), x), x); }
      else if (t == 2) {
        auto p = lower_bound(ref.begin(), ref.end(), x);
        bool has = p != ref.end() && *p == x;
        assert(erase(o, x) == has);
        if (has) ref.erase(p);
      } else if (t == 3) {
        assert(Rank(o, x) == lower_bound(ref.begin(), ref.end(), x) - ref.begin());
        if (ref.size()) { int k = rnd(1, ref.size()); assert(kth(o, k)->data == ref[k - 1]); }
      } else if (ref.size()) {   // interval: positions [l, r], 1-base
        int l = rnd(1, ref.size()), r = rnd(l, ref.size());
        interval(o, l, r);
        assert(got == vector<int>(ref.begin() + l - 1, ref.begin() + r));
        intervals++;
      }
      assert(sz(o) == (int)ref.size());
      ops++;
    }
    assert(all(o) == ref);
    destroy(o);
  }
  printf("%ld ops (insert/erase/Rank/kth/interval) vs sorted vector, %ld intervals checked\n", ops, intervals);
}
