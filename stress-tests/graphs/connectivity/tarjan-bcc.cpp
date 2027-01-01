// Brute force: an edge is a bridge, or a node an articulation point, when
// removing it increases the number of connected components.
#include "graphs/connectivity/tarjan-bcc.cpp"
#include "stress.h"
using stress::rnd;

int components(int n, vector<pair<int, int>> &edges, int skip_edge, int skip_node) {
  vector<int> label(n);
  iota(label.begin(), label.end(), 0);
  for (int i = 0; i < (int)edges.size(); i++) {
    auto [u, v] = edges[i];
    if (i == skip_edge || u == skip_node || v == skip_node) continue;
    int from = label[u], to = label[v];
    for (int &l : label) if (l == from) l = to;
  }
  set<int> distinct;
  for (int i = 0; i < n; i++) if (i != skip_node) distinct.insert(label[i]);
  return distinct.size();
}

int main() {
  for (int it = 0; it < 500; it++) {
    int n = rnd(1, 10), m = rnd(0, 2 * n);
    vector<pair<int, int>> edges;
    tarjan_bcc t(n);
    for (int i = 0; i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      if (u == v) continue;  // parallel edges are allowed, self-loops are not
      edges.push_back({u, v});
      t.add_edge(u, v);
    }
    t.solve();
    int base = components(n, edges, -1, -1);
    for (int i = 0; i < (int)edges.size(); i++)
      CHECK(t.is_bridge(i) == (components(n, edges, i, -1) > base));
    for (int v = 0; v < n; v++) {
      // Removing an isolated node removes its component, so compare only
      // nodes that have edges.
      bool isolated = true;
      for (auto [a, b] : edges) if (a == v || b == v) isolated = false;
      int without = components(n, edges, -1, v);
      CHECK(t.is_art(v) == (!isolated && without > base));
    }
    for (int i = 0; i < (int)edges.size(); i++) CHECK(t.component(i) >= 0 && t.component(i) < t.nbc);
  }
}
