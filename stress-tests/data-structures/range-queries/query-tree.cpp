// Offline dynamic connectivity: every edge is alive during an interval of
// time. Brute force: count the components of the live edges at each time.
#include "data-structures/union-find/union-find-rollback.cpp"
#include "data-structures/range-queries/query-tree.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 500; it++) {
    int n = rnd(1, 10), times = rnd(1, 12), m = rnd(0, 15);
    query_tree qt(times, n);
    vector<array<int, 4>> edges;  // u, v, first time, last time
    for (int i = 0; i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      int l = rnd(0, times - 1), r = rnd(l, times - 1);
      edges.push_back({u, v, l, r});
      qt.add(edge_query(u, v), l, r);
    }
    vector<int> ans = qt.getAns();
    for (int t = 0; t < times; t++) {
      vector<int> label(n);
      iota(label.begin(), label.end(), 0);
      for (auto [u, v, l, r] : edges) {
        if (t < l || r < t) continue;
        int from = label[u], to = label[v];
        for (int &x : label) if (x == from) x = to;
      }
      CHECK(ans[t] == (int)set<int>(label.begin(), label.end()).size());
    }
  }
}
