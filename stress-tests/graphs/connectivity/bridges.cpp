// Brute force: an edge is a bridge when removing it disconnects its ends.
// The graphs have parallel edges and several components.
#include "graphs/connectivity/bridges.cpp"
#include "stress.h"
using stress::rnd;

int components(int n, vector<pair<int, int>> &edges, int skip_edge) {
  vector<int> label(n);
  iota(label.begin(), label.end(), 0);
  for (int i = 0; i < (int)edges.size(); i++) {
    if (i == skip_edge) continue;
    int from = label[edges[i].first], to = label[edges[i].second];
    for (int &l : label) if (l == from) l = to;
  }
  return set<int>(label.begin(), label.end()).size();
}

int main() {
  for (int it = 0; it < 1000; it++) {
    int n = rnd(1, 10), m = rnd(0, 2 * n);
    vector<pair<int, int>> edges;
    vector<vector<int>> adj(n);
    for (int i = 0; i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      if (u == v) continue;
      edges.push_back({u, v});
      adj[u].push_back(v), adj[v].push_back(u);
    }
    int base = components(n, edges, -1);
    multiset<pair<int, int>> expected, got;
    for (int i = 0; i < (int)edges.size(); i++)
      if (components(n, edges, i) > base) expected.insert(minmax(edges[i].first, edges[i].second));
    Bridges b(adj);
    for (auto [u, v] : b.bridges) got.insert(minmax(u, v));
    CHECK(got == expected);
  }
}
