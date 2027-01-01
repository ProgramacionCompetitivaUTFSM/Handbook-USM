// walk(k) is the first index whose prefix sum reaches k, for non-negative
// values. It returns n when k is not positive or the total is below k.
#include "data-structures/range-queries/fenwick-tree.cpp"
#include "data-structures/range-queries/fenwick-tree-with-walk.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 500; it++) {
    int n = rnd(1, 40);
    vector<ll> a(n);
    for (ll &x : a) x = rnd(0, 3);
    fenwick_tree_with_walk from_vector(a), from_size(n);
    for (int i = 0; i < n; i++) from_size.add(i, a[i]);
    for (int q = 0; q < 100; q++) {
      if (rnd(0, 2) == 0) {
        int p = rnd(0, n - 1);
        ll d = rnd(-a[p], 3);
        a[p] += d;
        from_vector.add(p, d), from_size.add(p, d);
        continue;
      }
      ll k = rnd(-1, accumulate(a.begin(), a.end(), 0LL) + 1);
      ll expected = n, prefix = 0;
      for (int i = 0; i < n && k > 0; i++) {
        prefix += a[i];
        if (prefix >= k) { expected = i; break; }
      }
      CHECK(from_vector.walk(k) == expected);
      CHECK(from_size.walk(k) == expected);
    }
  }
}
