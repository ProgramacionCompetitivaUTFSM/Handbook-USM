// Brute force: a plain array. Covers the example in the file (range add,
// range sum) and range assign with range sum, where the order of the
// updates matters.
#include "data-structures/range-queries/iterative-segment-tree-lazy.cpp"
#include "stress.h"
using stress::rnd;

struct assign_lazy {
  ll val = 0;
  bool active = false;
  bool upd() { return active; }
};
void apply_assign(ll &v, assign_lazy &u, int sz) { v = u.val * sz; }
void push_assign(assign_lazy &from, assign_lazy &to, int) { to = from; }

template <class Tree, class Lazy, class Make, class Brute>
void check(Make make, Brute brute) {
  for (int it = 0; it < 500; it++) {
    int n = rnd(1, 40);
    vector<ll> a(n);
    for (ll &x : a) x = rnd(-1000, 1000);
    Tree st(a);
    for (int q = 0; q < 100; q++) {
      int l = rnd(0, n - 1), r = rnd(l, n - 1);
      if (rnd(0, 1)) {
        ll v = rnd(-1000, 1000);
        st.update(l, r, make(v));
        for (int i = l; i <= r; i++) brute(a[i], v);
      } else {
        CHECK(st.query(l, r) == accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
      }
    }
  }
}

int main() {
  using add_tree = segment_tree_lazy<ll, lz, merge, applyUpd, pushUpd>;
  using assign_tree = segment_tree_lazy<ll, assign_lazy, merge, apply_assign, push_assign>;
  check<add_tree, lz>(
    [](ll v) { lz u; u.val = v; return u; }, [](ll &x, ll v) { x += v; });
  check<assign_tree, assign_lazy>(
    [](ll v) { return assign_lazy{v, true}; }, [](ll &x, ll v) { x = v; });
}
