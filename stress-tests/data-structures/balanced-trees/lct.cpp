// Reference: an edge list, with connectivity found by a graph search.
#include "data-structures/balanced-trees/lct.cpp"
#include "stress.h"
using stress::rnd;

bool connected(int n, const vector<pair<int, int>> &edges, int s, int t) {
  vector<bool> seen(n);
  seen[s] = true;
  for (int round = 0; round < n; round++)
    for (auto [u, v] : edges)
      if (seen[u] || seen[v]) seen[u] = seen[v] = true;
  return seen[t];
}

int main() {
  for (int it = 0; it < 500; it++) {
    int n = rnd(1, 12);
    link_cut lc(n);
    vector<pair<int, int>> edges;
    for (int q = 0; q < 150; q++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      if (!edges.empty() && rnd(0, 3) == 0) {
        int i = rnd(0, edges.size() - 1);
        tie(u, v) = edges[i];
        if (rnd(0, 1)) swap(u, v);
        lc.cut(u, v);
        edges.erase(edges.begin() + i);
        CHECK(!lc.connected(u, v));
        continue;
      }
      bool expected = connected(n, edges, u, v);
      CHECK(lc.connected(u, v) == expected);
      if (!expected) lc.link(u, v), edges.push_back({u, v});
    }
  }
}
