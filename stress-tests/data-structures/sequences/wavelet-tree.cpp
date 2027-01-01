// Brute force: scan or sort the range.
#include "data-structures/sequences/succinct-indexable-dictionary.cpp"
#include "data-structures/sequences/wavelet-tree.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 500; it++) {
    int n = rnd(1, 80), bits = rnd(1, 6);
    vector<int> a(n);
    for (int &x : a) x = rnd(0, (1 << bits) - 1);
    vector<int> input = a;  // the constructor reorders its argument
    wavelet_tree<int, 6> wt(input);
    for (int q = 0; q < 100; q++) {
      int l = rnd(0, n - 1), r = rnd(l, n - 1), x = rnd(0, (1 << bits) - 1);
      vector<int> sorted(a.begin() + l, a.begin() + r + 1);
      sort(sorted.begin(), sorted.end());
      int k = rnd(0, r - l);
      CHECK(wt.kth_smallest(l, r, k) == sorted[k]);
      CHECK(wt.kth_largest(l, r, k) == sorted[r - l - k]);
      CHECK(wt.rank(x, r + 1) == count(a.begin(), a.begin() + r + 1, x));
      int below = 0;
      for (int i = l; i <= r; i++) below += a[i] < x;
      CHECK(wt.range_freq(l, r + 1, x) == below);
    }
  }
}
