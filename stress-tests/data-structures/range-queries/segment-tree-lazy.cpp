// Range add, range sum. Also covers the wrap-around form (a > b), which
// means [a, n - 1] and [0, b].
#include "data-structures/range-queries/segment-tree-lazy.cpp"
#include "stress.h"
using stress::rnd;

ll sum(ll a, ll b) { return a + b; }
void push_add(ll &parent, ll &child, int, int, int, int) { child += parent; }
void apply_add(ll &upd, ll &ans, int l, int r) { ans += upd * (r - l + 1); }

int main() {
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 40);
    vector<ll> a(n);
    for (ll &x : a) x = rnd(-1000, 1000);
    segment_tree_lazy<ll, ll, sum, push_add, apply_add> st(a);
    for (int q = 0; q < 100; q++) {
      int l = rnd(0, n - 1), r = rnd(0, n - 1);
      // Keep one query in four as a wrap-around range (l > r).
      if (l > r && rnd(0, 3)) swap(l, r);
      vector<int> idx;
      if (l <= r) for (int i = l; i <= r; i++) idx.push_back(i);
      else {
        for (int i = l; i < n; i++) idx.push_back(i);
        for (int i = 0; i <= r; i++) idx.push_back(i);
      }
      if (rnd(0, 1)) {
        ll v = rnd(-1000, 1000);
        for (int i : idx) a[i] += v;
        st.update(l, r, v);
      } else {
        ll expected = 0;
        for (int i : idx) expected += a[i];
        CHECK(st.query(l, r) == expected);
      }
    }
  }
}
