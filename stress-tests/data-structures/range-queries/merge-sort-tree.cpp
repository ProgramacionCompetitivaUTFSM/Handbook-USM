#include "data-structures/range-queries/merge-sort-tree.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 50);
    vector<int> a(n);
    for (int &x : a) x = rnd(-20, 20);
    merge_sort_tree<int> st(a);
    for (int q = 0; q < 100; q++) {
      int l = rnd(0, n - 1), r = rnd(l, n - 1), k = rnd(-22, 22);
      int expected = 0;
      for (int i = l; i <= r; i++) expected += a[i] > k;
      CHECK(st.query(l, r, k) == expected);
    }
  }
}
