// Brute force: the cheapest set of n - c edges without a cycle, where c is
// the number of components. The graph is undirected, so each edge is in
// both adjacency lists.
#include "data-structures/union-find/union-find.cpp"
#include "graphs/mst/kruskal.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 1000; it++) {
    int n = rnd(1, 7), m = rnd(0, 9);
    vector<array<ll, 3>> edges;
    vector<vector<pair<int, ll>>> G(n);
    for (int i = 0; i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      if (u == v) continue;
      ll w = rnd(-20, 20);
      edges.push_back({u, v, w});
      G[u].push_back({v, w}), G[v].push_back({u, w});
    }
    m = edges.size();
    int best_size = -1;
    ll expected = 0;
    for (int mask = 0; mask < (1 << m); mask++) {
      union_find uf(n);
      bool forest = true;
      ll cost = 0;
      for (int i = 0; i < m; i++)
        if (mask >> i & 1) forest &= uf.unionSet(edges[i][0], edges[i][1]), cost += edges[i][2];
      if (!forest) continue;
      int size = __builtin_popcount(mask);
      if (size > best_size || (size == best_size && cost < expected)) best_size = size, expected = cost;
    }
    vector<Edge> tree;
    CHECK(Kruskal(G, tree) == expected);
    CHECK((int)tree.size() == best_size);
    union_find uf(n);
    ll cost = 0;
    for (Edge e : tree) {
      CHECK(uf.unionSet(e.a, e.b));
      cost += e.w;
    }
    CHECK(cost == expected);
  }
}
