// Brute force: for every x, the minimum over the lines and segments that
// cover x.
#include "dynamic-programming/optimization/li-chao-segment.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 1000; it++) {
    int lo = rnd(-40, 40), hi = rnd(lo, lo + 50);
    LiChaoTree tree(lo, hi);
    vector<array<ll, 4>> added;  // slope, constant, first x, last x
    for (int q = 0; q < 60; q++) {
      int type = rnd(0, 3);
      ll m = rnd(-1000, 1000), c = rnd(-1000000, 1000000);
      if (type == 0) {
        added.push_back({m, c, lo, hi});
        tree.add_line({m, c});
      } else if (type == 1) {
        int l = rnd(lo, hi), r = rnd(l, hi);
        added.push_back({m, c, l, r});
        tree.add_segment({m, c}, l, r);
      } else {
        ll x = rnd(lo, hi), expected = INF;
        for (auto [a, b, l, r] : added)
          if (l <= x && x <= r) expected = min(expected, a * x + b);
        CHECK(tree.query(x) == expected);
      }
    }
  }
}
