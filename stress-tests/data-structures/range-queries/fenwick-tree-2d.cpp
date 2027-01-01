#include "data-structures/range-queries/fenwick-tree-2d.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 200; it++) {
    int n = rnd(1, 12), m = rnd(1, 12);
    vector<vector<ll>> a(n, vector<ll>(m));
    for (auto &row : a) for (ll &x : row) x = rnd(-1000, 1000);
    fenwick_tree_2d ft(a);
    for (int q = 0; q < 100; q++) {
      if (rnd(0, 1)) {
        int x = rnd(0, n - 1), y = rnd(0, m - 1);
        ll d = rnd(-1000, 1000);
        a[x][y] += d;
        ft.update(x, y, d);
      } else {
        int x1 = rnd(0, n - 1), x2 = rnd(x1, n - 1);
        int y1 = rnd(0, m - 1), y2 = rnd(y1, m - 1);
        ll expected = 0;
        for (int i = x1; i <= x2; i++)
          for (int j = y1; j <= y2; j++) expected += a[i][j];
        CHECK(ft.query(x1, y1, x2, y2) == expected);
      }
    }
  }
}
