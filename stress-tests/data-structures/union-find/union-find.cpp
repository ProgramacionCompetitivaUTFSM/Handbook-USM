#include "data-structures/union-find/union-find.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 30);
    union_find uf(n);
    vector<int> label(n);
    iota(label.begin(), label.end(), 0);
    for (int q = 0; q < 100; q++) {
      int x = rnd(0, n - 1), y = rnd(0, n - 1);
      if (rnd(0, 1)) {
        bool merged = uf.unionSet(x, y);
        CHECK(merged == (label[x] != label[y]));
        int from = label[x], to = label[y];
        for (int &l : label) if (l == from) l = to;
      } else {
        CHECK(uf.sameSet(x, y) == (label[x] == label[y]));
        CHECK(uf.size(x) == count(label.begin(), label.end(), label[x]));
      }
    }
  }
}
