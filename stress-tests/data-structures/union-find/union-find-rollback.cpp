// The brute force keeps the list of successful unions and rebuilds the
// components from it after every rollback.
#include "data-structures/union-find/union-find-rollback.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 300; it++) {
    int n = rnd(1, 20);
    union_find_rb uf(n);
    vector<pair<int, int>> unions;
    auto labels = [&]() {
      vector<int> label(n);
      iota(label.begin(), label.end(), 0);
      for (auto [x, y] : unions) {
        int from = label[x], to = label[y];
        for (int &l : label) if (l == from) l = to;
      }
      return label;
    };
    for (int q = 0; q < 100; q++) {
      int x = rnd(0, n - 1), y = rnd(0, n - 1), type = rnd(0, 2);
      vector<int> label = labels();
      if (type == 0) {
        bool merged = uf.unionSet(x, y);
        CHECK(merged == (label[x] != label[y]));
        if (merged) unions.push_back({x, y});
      } else if (type == 1) {
        uf.rb();
        if (!unions.empty()) unions.pop_back();
      } else {
        CHECK(uf.sameSet(x, y) == (label[x] == label[y]));
        CHECK(uf.size(x) == count(label.begin(), label.end(), label[x]));
        CHECK(uf.comps == (int)set<int>(label.begin(), label.end()).size());
      }
    }
  }
}
