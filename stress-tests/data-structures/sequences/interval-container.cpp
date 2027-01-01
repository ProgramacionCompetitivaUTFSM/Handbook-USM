// Reference: one flag for each unit cell [x, x + 1). The set must hold
// exactly the maximal runs of marked cells, so touching intervals merge.
#include "data-structures/sequences/interval-container.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 1000; it++) {
    int n = rnd(1, 25), low = rnd(-20, 0);
    set<pii> is;
    vector<bool> mark(n);
    for (int q = 0; q < 40; q++) {
      int l = rnd(0, n), r = rnd(l, n);
      bool add = rnd(0, 1);
      if (add) {
        auto at = addInterval(is, low + l, low + r);
        if (l == r) CHECK(at == is.end());
        else CHECK(at->first <= low + l && low + r <= at->second);
      } else {
        removeInterval(is, low + l, low + r);
      }
      for (int x = l; x < r; x++) mark[x] = add;
      set<pii> expected;
      for (int x = 0; x < n; x++) {
        if (!mark[x]) continue;
        int start = x;
        while (x < n && mark[x]) x++;
        expected.insert({low + start, low + x});
      }
      CHECK(is == expected);
    }
  }
}
