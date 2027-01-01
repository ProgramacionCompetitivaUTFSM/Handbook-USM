// On a maximum tree, walk(l, k) is the first index i >= l with a[i] >= k,
// or -1 when there is none.
#include "data-structures/range-queries/segment-tree.cpp"
#include "data-structures/range-queries/segment-tree-with-walk.cpp"
#include "stress.h"
using stress::rnd;

ll maximum(ll a, ll b) { return max(a, b); }

int main() {
  for (int it = 0; it < 500; it++) {
    int n = rnd(1, 40);
    vector<ll> a(n);
    for (ll &x : a) x = rnd(-20, 20);
    segment_tree_with_walk<ll, maximum> st(a);
    for (int q = 0; q < 100; q++) {
      if (rnd(0, 2) == 0) {
        int p = rnd(0, n - 1);
        a[p] = rnd(-20, 20);
        st.update(p, a[p]);
        continue;
      }
      int l = rnd(0, n - 1);
      ll k = rnd(-22, 22);
      int expected = -1;
      for (int i = l; i < n && expected == -1; i++) if (a[i] >= k) expected = i;
      CHECK(st.walk(l, k) == expected);
      CHECK(st.query(l, n - 1) == *max_element(a.begin() + l, a.end()));
    }
  }
}
