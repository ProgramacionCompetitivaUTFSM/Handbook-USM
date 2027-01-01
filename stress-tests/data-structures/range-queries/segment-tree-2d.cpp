// Brute force: merge every cell of the rectangle [l1, r1] x [l2, r2].
#include "data-structures/range-queries/segment-tree-2d.cpp"
#include "stress.h"
using stress::rnd;

ll add(ll a, ll b) { return a + b; }
ll take_min(ll a, ll b) { return min(a, b); }

template <ll merge_values(ll, ll)>
void check(ll limit) {
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 9), m = rnd(1, 9);
    vector<vector<ll>> a(n, vector<ll>(m));
    for (auto &row : a) for (ll &x : row) x = rnd(-limit, limit);
    segment_tree2d<ll, merge_values> st(a);
    for (int q = 0; q < 100; q++) {
      int l1 = rnd(0, n - 1), r1 = rnd(l1, n - 1);
      int l2 = rnd(0, m - 1), r2 = rnd(l2, m - 1);
      if (rnd(0, 1)) {
        a[l1][l2] = rnd(-limit, limit);
        st.update(l1, l2, a[l1][l2]);
        continue;
      }
      ll expected = a[l1][l2];
      for (int i = l1; i <= r1; i++)
        for (int j = l2; j <= r2; j++)
          if (i != l1 || j != l2) expected = merge_values(expected, a[i][j]);
      CHECK(st.query(l1, r1, l2, r2) == expected);
    }
  }
}

int main() {
  check<add>(1e15);
  check<take_min>(4e18);
}
