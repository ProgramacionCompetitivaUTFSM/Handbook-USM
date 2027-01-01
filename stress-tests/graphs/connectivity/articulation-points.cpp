// Brute force: a node is an articulation point when removing it splits its
// component. The graphs have several components. The structure is built
// on memory filled with INT_MAX, so a counter that is never initialized
// overflows.
#include "graphs/connectivity/articulation-points.cpp"
#include "stress.h"
using stress::rnd;

int components(int n, vector<pair<int, int>> &edges, int skip_node) {
  vector<int> label(n);
  iota(label.begin(), label.end(), 0);
  for (auto [u, v] : edges) {
    if (u == skip_node || v == skip_node) continue;
    int from = label[u], to = label[v];
    for (int &l : label) if (l == from) l = to;
  }
  set<int> distinct;
  for (int i = 0; i < n; i++) if (i != skip_node) distinct.insert(label[i]);
  return distinct.size();
}

int main() {
  for (int it = 0; it < 1000; it++) {
    int n = rnd(1, 10), m = rnd(0, 2 * n);
    vector<pair<int, int>> edges;
    vector<vector<int>> adj(n);
    vector<bool> has_edge(n);
    for (int i = 0; i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      if (u == v) continue;
      edges.push_back({u, v});
      adj[u].push_back(v), adj[v].push_back(u);
      has_edge[u] = has_edge[v] = true;
    }
    int base = components(n, edges, -1);
    set<int> expected;
    for (int v = 0; v < n; v++)
      if (has_edge[v] && components(n, edges, v) > base) expected.insert(v);
    alignas(ArticulationPoints) unsigned char memory[sizeof(ArticulationPoints)];
    for (size_t i = 0; i + sizeof(int) <= sizeof(memory); i += sizeof(int)) {
      int dirty = INT_MAX;
      memcpy(memory + i, &dirty, sizeof(int));
    }
    ArticulationPoints *ap = new (memory) ArticulationPoints(adj);
    CHECK(ap->points == expected);
    ap->~ArticulationPoints();
  }
}
