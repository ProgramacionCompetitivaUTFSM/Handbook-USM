// Brute force: merge the range from left to right. The affine merge is not
// commutative, so it also checks the order of the blocks.
#include "data-structures/range-queries/sqrt-decomposition.cpp"
#include "stress.h"
using stress::rnd;

using affine = pair<ll, ll>;
affine compose(affine f, affine g) {
  return {f.first * g.first % 1009, (f.second * g.first + g.second) % 1009};
}
affine take_min(affine f, affine g) { return min(f, g); }

template <affine merge_values(affine, affine)>
void check() {
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 40);
    vector<affine> a(n);
    for (auto &x : a) x = {rnd(0, 1008), rnd(0, 1008)};
    sqrt_decomp<affine, merge_values> sd(a);
    for (int q = 0; q < 100; q++) {
      int l = rnd(0, n - 1), r = rnd(l, n - 1);
      if (rnd(0, 1)) {
        a[l] = {rnd(0, 1008), rnd(0, 1008)};
        sd.update(l, a[l]);
        continue;
      }
      affine expected = a[l];
      for (int i = l + 1; i <= r; i++) expected = merge_values(expected, a[i]);
      CHECK(sd.query(l, r) == expected);
    }
  }
}

int main() {
  check<compose>();
  check<take_min>();
}
