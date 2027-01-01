#include "data-structures/range-queries/fenwick-tree.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 50);
    vector<ll> a(n);
    for (ll &x : a) x = rnd(-1000, 1000);
    fenwick_tree from_vector(a), from_size(n);
    for (int i = 0; i < n; i++) from_size.add(i, a[i]);
    for (int q = 0; q < 100; q++) {
      if (rnd(0, 1)) {
        int p = rnd(0, n - 1);
        ll d = rnd(-1000, 1000);
        a[p] += d;
        from_vector.add(p, d), from_size.add(p, d);
      } else {
        int l = rnd(0, n - 1), r = rnd(l, n - 1);
        ll expected = accumulate(a.begin() + l, a.begin() + r + 1, 0LL);
        CHECK(from_vector.sum(l, r) == expected);
        CHECK(from_size.sum(l, r) == expected);
      }
    }
  }
}
